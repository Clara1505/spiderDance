# SpiderDance — chorégraphier un essaim de robots

Projet PROJEX (EPITA) : faire danser un groupe de robots araignées SEALK en les coordonnant par une API de
communication, et démontrer des comportements collectifs à travers une chorégraphie. Domaine : systèmes
embarqués, robotique distribuée et coordination multi-robots.

**Équipe** : Clara SION SAUNIER, Rachel DIGNA, Eva DOUMBE NGANGUE, Aida GOUMBLE.
**Tuteurs** : Loïca AVANTHEY, Laurent BEAUDOIN (SEAL, EPITA).

## Principe

Un ordinateur pilote 3 robots par Wi-Fi et HTTP. La chorégraphie est calée sur une musique : chaque
mouvement est envoyé à l'instant d'un temps de la musique, compté depuis le départ du morceau. Cet instant
ne dépend pas de la fin du mouvement précédent, donc un retard sur un pas ne se reporte pas sur le suivant
(ADR-006). Le firmware des robots, repris de l'an dernier, a été modifié pour lire les ordres pendant
qu'un mouvement est en cours. Détails : `docs/04-choix-techniques/`.

Résultats du passage complet du 14/12/2026 (EXP-004), d'après les journaux de l'ordinateur : 164 ordres
reçus sur 164 ; ordre envoyé aux 3 robots à 1 ms près et reçu à 19 ms près en médiane ; l'écart ne grossit
pas au fil de la danse. La vidéo du passage, filmée en plan fixe, a permis de vérifier à l'œil que les
robots partent ensemble.

## Où trouver quoi

| Chemin | Contenu |
|---|---|
| `spider_SEALK/` | Firmware Arduino des robots (repris de l'an dernier, modifié) |
| `mix-musique/` | Fabrication du mix, chorégraphie, lecteur de chorégraphie, journaux des passages |
| `mesure_mouvements.py` | Mesure de la durée de chaque mouvement sur un robot (route `/api/timing`) |
| `spider_cli.py` | Client en ligne de commande (repris de l'an dernier) |
| `spider_SEALK/outils/` | Outils écrits par nous : test du câblage, test de maintien, envoi à plusieurs robots, latence, aide à la lecture de la vidéo |
| `docs/01-contexte-besoins.md` | Contexte, besoins, contraintes |
| `docs/02-probleme-objectifs.md` | Problématique, objectifs, périmètre, risques |
| `docs/03-etat-de-l-art.md` | Robot SEALK, travaux antérieurs, techniques transposables |
| `docs/04-choix-techniques/` | Décisions (ADR-001 à ADR-006), schéma système, tableaux comparatifs |
| `docs/05-experimentations/` | Fiches d'expérience (EXP-001 à EXP-005) et données brutes |
| `docs/06-validation-resultats.md` | Objectifs visés contre obtenus, principaux chiffres, limites |
| `docs/guide-calibration.md` | Calibration d'un robot pas à pas |
| `docs/gestion-projet.md` | Timeline, planning, répartition, risques |
| `docs/reproductibilite.md` | Matériel, versions, procédure, code repris / modifié / écrit par nous |
| `docs/journal/` | Journal de bord daté |
| `docs/sources.bib` | Bibliographie |

## Créer le mix musical

Le mix enchaîne 5 extraits, **sans changer leur tempo**, avec des transitions (rembobinage, freinage).
Il dure 232 temps, soit environ 118 s. Le script produit aussi `carte_temps.csv`, l'instant de chacun des
232 temps, que la chorégraphie utilise.

**Les fichiers audio ne sont pas dans le dépôt** : ce sont des morceaux protégés par le droit d'auteur.
Chacun doit utiliser ses propres fichiers, obtenus légalement (achat, par exemple).

### 1. Prérequis

- Python 3 (bibliothèque standard seulement pour le mix).
- ffmpeg dans le PATH. Windows : `winget install Gyan.FFmpeg`, puis rouvrir le terminal.
  Linux : `sudo apt install ffmpeg`. macOS : `brew install ffmpeg`.

### 2. Placer les morceaux

Créer le dossier `mix-musique/musiques/` (ignoré par git) et y mettre les 5 fichiers, avec exactement
ces noms :

| Fichier | Morceau | Durée de la version utilisée | Début de l'extrait | Tempo | Longueur |
|---|---|---|---|---|---|
| `the_robots.mp3` | Kraftwerk — The Robots | 6 min 13 s | 64,0 s | 115,8 BPM | 16 mesures |
| `around_the_world.mp3` | Daft Punk — Around the World | 7 min 10 s | 60,0 s | 122 BPM | 8 mesures |
| `macarena.mp3` | Los del Rio — Macarena | 3 min 43 s | 37,2 s | 102,5 BPM | 8 mesures |
| `gangnam_style.mp3` | PSY — Gangnam Style | 4 min 12 s | 60,0 s | 132 BPM | 10 mesures |
| `thriller.mp3` | Michael Jackson — Thriller (version courte) | 3 min 21 s | 112,0 s | 117,5 BPM | 16 mesures |

Ces réglages sont dans la liste `SECTIONS` en tête de `mix_spiderdance.py`. Le début de chaque extrait doit
tomber sur le premier temps d'une mesure : il dépend de la version du morceau. Avec une autre version
(durée différente), il faut le régler à nouveau (étape 4).

### 3. Fabriquer le mix

```bash
cd mix-musique
python mix_spiderdance.py --dossier musiques --click
```

Sorties, dans `mix-musique/` (ignorées par git sauf `carte_temps.csv`) :

- `mix_spiderdance.wav` : le mix ;
- `mix_spiderdance_click.wav` : le mix avec un bip sur chaque temps (plus aigu sur le premier temps de
  chaque mesure) ;
- `carte_temps.csv` : `temps;mesure;temps_dans_mesure;debut_s;section;bpm`, un temps par ligne.

Le script affiche chaque section (tempo, mesures, instant de début et de fin) puis le total : 58 mesures,
232 temps, environ 118 s.

### 4. Vérifier à l'oreille

Écouter `mix_spiderdance_click.wav` : les bips doivent tomber sur les temps de la musique, le bip aigu sur
le « 1 » de chaque mesure. Si une section est décalée :

1. ouvrir le morceau d'origine dans Audacity et relever l'instant d'un premier temps de mesure ;
2. le reporter dans `debut_s` de la section, dans `SECTIONS` (nombre avec un point : `37.2`) ;
3. vérifier le tempo (`bpm`) avec un compteur de BPM si les bips dérivent au fil de la section ;
4. relancer l'étape 3.

Si la carte des temps change, la chorégraphie (`choregraphie.csv`, qui désigne les temps par leur numéro)
reste valable, mais il faut relancer `python choregraphie.py --verifier`.

### 5. Repérer des moments de la musique (facultatif)

`reperes.py` cale des moments choisis (une phrase chantée, par exemple) sur le temps le plus proche, à
partir d'instants relevés dans Audacity :

```bash
python reperes.py labels mes_reperes.txt
```

Résultat dans `reperes.csv`. Détails en tête du script.

## Jouer la chorégraphie

Dans `mix-musique/` (bibliothèque Python `requests` nécessaire : `pip install requests`) :

```bash
python choregraphie.py --verifier
python choregraphie.py --a-blanc
python choregraphie.py --robot vert=<IP> --robot rose=<IP> --robot orange=<IP>
```

1. `--verifier` : contrôle la chorégraphie sans robot (temps, commandes, chevauchements).
2. `--a-blanc` : la musique joue et le terminal affiche chaque mouvement, sans robot.
3. Spectacle : robots calibrés, connectés au même réseau que l'ordinateur, posés au sol dans un espace
   dégagé. Chaque passage écrit un journal `journal_choregraphie_<heure>.csv`.

Format de `choregraphie.csv` : ADR-005.

## Sécurité du dépôt

Ce dépôt est **public**. Ne jamais y mettre d'identifiants Wi-Fi, de mots de passe, d'adresses privées ni de
fichiers audio ou vidéo protégés : ils restent en local, dans des fichiers ignorés par git (voir
`.gitignore`).

## Sécurité du matériel

Ne jamais programmer une araignée allumée. Poser le robot sur les plots quand il est allumé et relié au
câble. Tester dans un espace dégagé. Respecter la plage min/max de chaque servomoteur.

## État

Démonstrateur terminé avec 3 robots (le 4e n'est pas calibré). Livrables envoyés le 14 décembre 2026,
soutenance le 16 décembre 2026.
