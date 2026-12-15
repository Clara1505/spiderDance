# Reproductibilité

> **Statut** : v1.0 — état à la fin du projet, à valider par l'équipe
> **Dernière mise à jour** : 2026-12-14
> **Légende** : `[FAIT]` vérifié et sourcé · `[HYPOTHÈSE]` raisonnement non vérifié · `[À VÉRIFIER]` plausible mais non confirmé · `[À COMPLÉTER]` information à fournir après les essais
> **Citations** : `[@ID, localisation]`, clés définies dans `docs/sources.bib`

Objectif : permettre à un tiers de **refaire le projet de zéro, sans connaissances préalables et sans notre
code** [@S28]. Ce fichier rassemble ce qu'il faut pour cela ; le rapport final le reprend en le
**décrivant**, pas seulement en le citant.

Rien dans ce fichier ne doit contenir de vrais identifiants (Wi-Fi, mots de passe) : le dépôt est public.

## 1. Matériel

| Élément | Quantité | Détail | Statut |
|---|---|---|---|
| Araignées SEALK | 4 | 4 pattes × 3 servomoteurs [@S04, ch. 1 p. 7] ; un robot par membre de l'équipe, à domicile ; essais à plusieurs robots à l'école (déclaré par l'équipe, 2026-11-22) | Inventaire du 2026-11-22 (issue M1a) : état bon pour les robots 1 à 3 (déclaré) ; robot n° 4 : nom et limites relevés le 2026-11-27, électronique et état `[À COMPLÉTER]` |
| Carte de contrôle de chaque robot | une par robot | Arduino Nano d'origine (SunFounder Nano V4.0, déclaré), remplacée par une Arduino Nano RP2040 Connect (module Wi-Fi NINA-W102) sur les 4 robots (déclaré, 2026-11-22) | Déclaré ; `[À VÉRIFIER]` sur le robot n° 4 |
| Électronique d'alimentation | une par robot | Carte mère d'origine « Servo Control Board Wireless Version for Arduino Nano and NRF24L01 » (déclaré, robots 1 à 3) [@S03, §2.1] | Robot n° 4 `[À COMPLÉTER]` |
| Alimentation | une par robot | 2 piles Li-Ion rechargeables de 3,7 V par robot, plus des piles de rechange ; chargeur secteur (déclaré, 2026-11-22) [@S04, ch. 1 p. 7] | Piles chargées (déclaré) |
| Mire de calibration, règle, plots | — | Pour la calibration et les essais robot allumé [@S04, ch. 3 ; @S05, ch. 1 p. 8]. Mire et plots chez chaque membre ; pas de règle commune, chacune utilise la sienne (déclaré, 2026-11-22) | Matériel des tuteurs ; disponible (déclaré) |
| Câbles USB | un par robot | Câble USB B, se branche directement sur la RP2040 Connect (déclaré, 2026-11-22) | Connecteur exact `[À VÉRIFIER]` |
| Ordinateur (poste de contrôle) | 1 | Windows ; Python 3 avec `requests` ; ffmpeg (mix et lecture de la musique) ; Arduino IDE 2.3.11. Désactiver le proxy système pour les requêtes vers les robots (`NO_PROXY`) si l'ordinateur en a un | Versions exactes de Python et de `requests` `[À COMPLÉTER]` |
| Point d'accès Wi-Fi | 1 | Exigence : réseau local sans isolation des appareils [@S03, §9.2]. Utilisé : partage de connexion d'un iPhone, avec l'option « Maximiser la compatibilité » activée (2,4 GHz) : sans elle, ORANGE A ne se connectait pas (EXP-001) | Fonctionne avec 3 robots (EXP-002, EXP-004) |
| Caméra | 1 | iPhone 17 Pro **posé, en plan fixe**, les 3 robots visibles en entier. Vidéo du 14/12 : 30 images/s, 1280 × 720 après envoi par WhatsApp (EXP-004). Garder le fichier d'origine | Utilisé le 14/12 |
| Batteries | — | Charger toutes les batteries avant chaque passage : avec une batterie faible, un robot se fige ou redémarre en plein mouvement (EXP-003) | Tension à relever `[À FAIRE]` |

## 2. Inventaire et calibration par robot

Un tableau par robot, rempli pendant EXP-001 (calibration [@S04, ch. 3 p. 13-14]).

| `SPIDER_ID` | Nom / couleur | Carte | Valeurs min/max des servomoteurs (couvercle de la boîte) | Corrections (R2, R1, L1, L2) | Test de base | Test avancé |
|---|---|---|---|---|---|---|
| 10 | PINK A (boîte KSPR02) | Arduino Nano RP2040 Connect | R2 : H 50-175, F 5-135, T 55-175 ; R1 : H 5-130, F 50-175, T 5-125 ; L1 : H 5-125, F 55-175, T 10-140 ; L2 : H 55-175, F 5-135, T 40-170 | R2 {107.5, 70, 24} ; R1 {104.5, 56.5, 9} ; L1 {98.8, 84.1, 49.8} ; L2 {114.4, 63.7, 39.7} | Réussi (2026-12-07) | Réussi (2026-12-07) |
| 4 | ORANGE A (boîte KSPR12) | Arduino Nano RP2040 Connect | R2 : H 45-165, F 10-125, T 60-170 ; R1 : H 20-130, F 50-170, T 5-120 ; L1 : H 5-115, F 60-175, T 10-135 ; L2 : H 50-170, F 10-130, T 55-170 | R2 {76.5, 75, 36} ; R1 {78.5, 71, 26} ; L1 {88.5, 72.5, 27} ; L2 {81, 76, 40} (itération 5) | Fait, petite dérive non chiffrée | Fait |
| 15 | FLUO GREEN B (boîte KSPR270) | Arduino Nano RP2040 Connect | R2 : H 55-175, F 0-145, T 55-170 ; R1 : H 5-125, F 40-175, T 5-130 ; L1 : H 5-130, F 50-175, T 10-130 ; L2 : H 50-170, F 5-125, T 35-160 | R2 {100, 66, 30} ; R1 {99, 73, 40} ; L1 {102, 79, 30} ; L2 {98, 85, 40} | Non joué tel quel ; trajectoire « JPO DANCE » jouée (déclaré) | Idem |
| 9 | YELLOW A | Arduino Nano RP2040 Connect (déclaré) | R2 : H 50-175, F 5-125, T 35-155 ; R1 : H 15-105, F 55-175, T 15-125 ; L1 : H 25-110, F 40-155, T 15-135 ; L2 : H 40-170, F 15-120, T 55-155 | `[À COMPLÉTER]` | `[À COMPLÉTER]` | `[À COMPLÉTER]` |

Les `SPIDER_ID` sont lus dans `corrections.h` d'après le nom du robot [@S06, corrections.h l. 19, 26, 32, 236]. Les valeurs
min/max viennent des couvercles des boîtes [@S05, ex. 3 p. 22] ; dernier contrôle inscrit : 29/01/2026 (PINK A),
28/01/2026 (ORANGE A, FLUO GREEN B), 05/06/2026 (YELLOW A). Elles diffèrent de celles de `corrections.h` pour PINK A (11 servomoteurs sur 12)
ORANGE A (L1 F, L2 H min) et YELLOW A (L1 F min), pas pour FLUO GREEN B [@S06, corrections.h l. 138-156, 236-249, 254-272, 349-367]. Décision
d'équipe du 2026-11-22 : les valeurs des couvercles font référence.

**PINK A (EXP-001)** : corrections tirées de la moyenne de deux mesures avec corrections neutres, puis ajustées
pour L1 et L2 d'après la vérification (méthode décrite dans EXP-001, non prévue par [@S04]). Vérification finale
par rapport à (100, 70, 42), tolérance ± 5 mm [@S04, ch. 3 p. 14] (ORANGE A et FLUO GREEN B : détail dans EXP-001,
écarts jusqu'à 8 mm, acceptés pour la démonstration) :

| Patte | Mesure (x, y, z) | Résultat |
|---|---|---|
| R1 | 100, 73, 41 | Dans la tolérance |
| L1 | 104, 72, 38 | Dans la tolérance |
| L2 | 107, 63, 41 (mesure précédente : 104, 67, 41) | À la limite : écart du même ordre que la précision de mesure |
| R2 | 93, 75, 25 | Hors tolérance : le fémur devrait dépasser sa limite basse (5°) ; écart accepté par les tuteurs (2026-12-06) |

## 3. Logiciel : ce qui est repris, modifié ou écrit par nous

Classement exigé par la décision de reprise du code (ADR-001). Auteurs d'après l'historique git.

| Élément | Source | Statut | Ce qui a été fait | Référence |
|---|---|---|---|---|
| `spider_SEALK.ino` | [@S06, spider_SEALK.ino] | Repris et **modifié** | Mapping des broches de [@S05, ch. 1 p. 8] (vérifié servo par servo) ; en calibration, pose envoyée une seule fois ; en mode WIFI, lecture des ordres pendant les mouvements (Rachel, v2) | EXP-001, EXP-003 |
| `motors.h` | [@S06, motors.h] | Repris et **modifié** | Un angle n'est envoyé au servomoteur que s'il a changé | EXP-001 |
| `corrections.h` | [@S06, corrections.h] | Repris et **modifié** | Limites des couvercles ; corrections de PINK A, ORANGE A, FLUO GREEN B ; erreur de compilation si aucun `SPIDER_ID` n'est choisi | EXP-001 |
| `trajectory.h`, `trajectory.cpp` | [@S06] | Repris et **modifié** | `Trajectory::clear()` remet la trajectoire à zéro (limite de 60 entrées) ; `setup()` vide en mode WIFI (Aïda, Clara) | EXP-003 |
| `body.h` | [@S06, body.h] | Repris et **modifié** | Chronométrage de chaque commande pour `/api/timing` (Aïda) ; pause de 300 ms qui continue à lire le Wi-Fi (Rachel, v2) | EXP-003, EXP-005 |
| `legcontroller.h` | [@S06] | Repris et **modifié** | Vérification du Wi-Fi toutes les 20 ms pendant un mouvement (Rachel, v2). Effet de bord : mouvements 9 à 14 % plus courts `[HYPOTHÈSE sur la cause]` | EXP-003, EXP-005 |
| `wifi.h`, `wifi.cpp` (serveur HTTP du robot, port 2021) | [@S06, wifi.cpp, wifi.h] | Repris et **modifié** | Identifiants sortis du code (`secrets.h`) ; route `/api/timing` et reconnexion Wi-Fi automatique (Aïda) ; ordres mis en file pendant un mouvement, réponse 503 si la file est pleine, route `/api/status` (Rachel, v2) | ADR-003, EXP-003 |
| `spider_SEALK/outils/test_mapping/test_mapping.ino` | — | **Écrit par nous** | Fait bouger un servomoteur à la fois pour vérifier le câblage | EXP-001 |
| `spider_SEALK/outils/test_maintien/test_maintien.ino` | — | **Écrit par nous** | Pose fixe envoyée une seule fois, sans le reste du firmware (diagnostic des à-coups) | EXP-001 |
| `spider_SEALK/outils/multi_spider.py`, `latence.py` | — | **Écrit par nous** | Envoi d'un ordre à plusieurs robots ; mesure de latence et de pertes | EXP-002 |
| `spider_SEALK/outils/mesure_video.py` | — | **Écrit par nous** | Aide à la lecture d'une vidéo en plan fixe : repère quand chaque robot bouge (indicatif) | EXP-004 |
| `mesure_mouvements.py` | — | **Écrit par nous** (Aïda) | Durée de chaque mouvement par `/api/timing` | EXP-005 |
| `mix-musique/mix_spiderdance.py`, `reperes.py` | — | **Écrit par nous** (Aïda) | Mix de 5 morceaux au tempo d'origine, carte des 232 temps ; repères dans la musique | ADR-006, README |
| `mix-musique/choregraphie.py` | — | **Écrit par nous** (Aïda) | Lecteur de chorégraphie : horaire absolu, vérifications, mode à blanc, journal | ADR-005, ADR-006 |
| `mix-musique/choregraphie.csv` | — | **Écrit par nous** (Aïda, Rachel) | La chorégraphie : 164 ordres pour 3 robots | ADR-005 |
| Superviseur multi-robots | [@S07] | Repris, **non utilisé** pour la démo | — | ADR-002 |
| Client en ligne de commande | [@S08] | Repris, utilisé pour les premiers essais Wi-Fi | Ajout dans le dépôt (Clara) | — |

Crédits : rapport de l'an dernier par Célian Crépin et Maxence Dupont [@S03] ; tout le code fourni (S06 à S08)
est de Célian Crépin et Maxence Dupont (déclaré par l'équipe, 2026-11-18). Selon le rapport, le Wi-Fi et
l'interface de pilotage sont de Maxence Dupont [@S03, §1.4]. L'auteur de chaque fichier n'est pas indiqué
dans le code : la répartition fichier par fichier reste inconnue (non bloquant).

## 4. Procédure de mise en route (à compléter après les essais)

> Chaque étape doit être **testée par un membre de l'équipe qui n'a pas écrit le code** avant d'être
> déclarée reproductible (objectif O6).

**Règles de sécurité** (à rappeler à chaque manipulation) :
- ne jamais programmer l'araignée allumée [@S04, ch. 1 p. 7 ; @S05, ch. 1 p. 8] ;
- poser l'araignée sur les plots quand elle est allumée et reliée au câble [@S05, ch. 1 p. 8] ;
- tester dans un espace dégagé [@S04, ch. 4 p. 15] ;
- respecter la plage min/max de chaque servomoteur [@S05, ex. 3 p. 22].

| # | Étape | Commande / action | Résultat attendu | Statut |
|---|---|---|---|---|
| 1 | Installer l'environnement de programmation | Arduino IDE, carte « Arduino Nano RP2040 Connect » ; câble USB **de données** (un câble de charge seule empêche la détection de la carte, constaté le 2026-11-27) | Carte visible dans Outils → Port | Fait (3 robots) |
| 2 | Vérifier le câblage puis calibrer chaque robot (par `SPIDER_ID`) | `spider_SEALK/outils/test_mapping/test_mapping.ino`, puis `docs/guide-calibration.md`, d'après [@S04, ch. 3 p. 13-14] | Pointes de pattes à ± 5 mm | Fait avec réserves (EXP-001) |
| 3 | Renseigner les identifiants Wi-Fi en local | `spider_SEALK/secrets.h` (valeurs factices dans le dépôt : ne pas committer les vraies) ; partage de connexion iPhone : activer « Maximiser la compatibilité » | Robot connecté au réseau, adresse IP affichée dans le moniteur série | Fait (3 robots) |
| 4 | Téléverser le firmware en mode `WIFI` (robot éteint) | Dans `spider_SEALK.ino` : `#define SEALK WIFI` ; dans `corrections.h` : le `SPIDER_ID` du robot, `CALIBRATION` et `VERIFY` commentés | `GET http://<IP>:2021/api/health` répond `{"ok":true,"status":"up"}` | Fait (3 robots) |
| 5 | Vérifier la liaison | `python spider_SEALK/outils/latence.py --robot vert=<IP> --robot rose=<IP> --robot orange=<IP>` | Aucune perte, médiane autour de 120 ms (EXP-002) | Fait |
| 6 | Fabriquer le mix | `README.md`, section « Créer le mix musical » | `mix_spiderdance.wav` et `carte_temps.csv` (232 temps) | Fait |
| 7 | Vérifier la chorégraphie sans robot | `python choregraphie.py --verifier`, puis `--a-blanc` | Aucune erreur ; mouvements affichés en musique | Fait |
| 8 | Jouer la chorégraphie sur les robots | Batteries chargées ; robots au sol, espacés ; `python choregraphie.py --robot vert=<IP> --robot rose=<IP> --robot orange=<IP>` | 0 ordre perdu (journal) ; robots synchronisés à l'œil | Fait le 14/12 (EXP-004) |
| 9 | Mesurer et filmer | Écarts : calculés à partir du journal `journal_choregraphie_<heure>.csv` (EXP-004) ; vidéo : téléphone posé en plan fixe, relue à l'œil (aide : `mesure_video.py`) | Écarts d'envoi et de réception entre robots ; robots qui partent ensemble à l'œil (EXP-004) | Fait le 14/12 |

Étapes 1 à 9 faites par l'équipe qui a écrit le code : la procédure n'a pas encore été rejouée par une
personne extérieure (objectif O6).

## 5. Versions

| Composant | Version utilisée | Statut |
|---|---|---|
| Arduino IDE / cœur de carte | Arduino IDE 2.3.11 ; cœur « Arduino Mbed OS Nano Boards » 4.6.0 (poste d'Eva) | Autres postes `[À VÉRIFIER]` |
| Bibliothèques | ArduinoQueue fournie dans `lib/` [@S06] ; WiFiNINA 2.1.1 ; Servo 1.3.0 ; Arduino_SpiNINA 0.0.2 (poste d'Eva) | |
| Python | Python 3 ; bibliothèques `requests` (lecteur de chorégraphie, outils), `opencv-python` et `numpy` (`mesure_video.py`) | Versions `[À COMPLÉTER]` |
| ffmpeg | Nécessaire pour `mix_spiderdance.py` (et `ffplay` pour jouer la musique) | Version `[À COMPLÉTER]` |
| Docker / Docker Compose | Non utilisé (superviseur S07 non utilisé) | |
| Lecture vidéo | Analyse par `mesure_video.py` ; contrôle à l'œil avec un lecteur vidéo quelconque | |

## 6. Fichiers de configuration locaux (non versionnés)

| Fichier | Contenu | Dans le dépôt |
|---|---|---|
| Identifiants Wi-Fi du firmware | SSID, mot de passe, nom d'hôte, dans `spider_SEALK/secrets.h` | Valeurs **factices** seulement |
| Adresses des robots | Données au lancement (`--robot nom=<IP>`), jamais dans un fichier versionné | — |
| Fichiers audio du mix | `mix-musique/musiques/` (morceaux protégés par le droit d'auteur, ignorés par git) | Non |

## 7. Résultats de référence

Passage complet du 14/12/2026, 3 robots (EXP-004) : 164 ordres, 0 perdu ; envoi aux 3 robots à 1 ms près ;
réception à 19 ms près en médiane (143 ms au pire) ; écart stable entre le début et la fin (journaux) ;
robots qui partent ensemble à l'œil sur la vidéo en plan fixe. Latence au repos : médiane 112 à
124 ms, 0 perte (EXP-002). Durées des mouvements : EXP-005. Données brutes : `docs/05-experimentations/`.

## Sources

- [@S03, §1.4, §2.1, §3.2, §9.2] ; [@S04, ch. 1, 3 et 4] ; [@S05, ch. 1 p. 8 et ex. 3 p. 22] ; [@S06] ; [@S07] ;
  [@S08] ; [@S28].
- ADR-001 à ADR-006 ; EXP-001 à EXP-005.