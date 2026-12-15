# ADR-005 — Format de description et d'exécution d'une chorégraphie

**Date** : 2026-11-17 ; mis à jour le 2026-12-14
**Statut** : Accepté, **modifié par l'ADR-006**. Le principe (un fichier texte lu et joué par l'ordinateur)
est conservé. Le format YAML par étapes proposé le 2026-11-17 a été remplacé par un fichier CSV calé sur
les temps de la musique, et l'attente de disponibilité (règle 3) par un horaire absolu.
**Citations** : `[@ID, localisation]`, clés définies dans `docs/sources.bib`
**Légende** : `[FAIT]` vérifié et sourcé · `[HYPOTHÈSE]` raisonnement non vérifié · `[À VÉRIFIER]` plausible mais non confirmé

---

## Contexte

Il faut décrire la chorégraphie et la faire jouer par 3 ou 4 robots, sur une musique.

Éléments connus :

- [FAIT] Mouvements de base : `stand`, `sit`, `step_forward(n)`, `step_back(n)`, `turn_left(n)`,
  `turn_right(n)`. Mouvements avancés : `crab_left`, `crab_right`, `rave`, `flex`, `say_hello`,
  `applaud_sym`, `applaud_wave`, `tap_leg`, `sputnik`, `scratch`, `pls`, `bolting`, `wings`
  [@S04, ch. 4 p. 15-16 et ch. 5 p. 17-18].
- [FAIT] Le firmware de l'an dernier ajoute `shuriken`, `skater`, `zouk` et `walk_dominance`
  [@S06, motion.h l. 88-126].
- [FAIT] L'API accepte des noms de commandes en majuscules (`FORWARD`, `SAY_HELLO`, `RAVE`…) avec un
  paramètre `n` ; durées, patte et vitesse sont fixées en dur [@S06, wifi.cpp l. 130-214].
- [FAIT] À la fin de chaque séquence de marche ou de rotation, le robot reprend sa pose de départ
  [@S05, §5.3 p. 26].
- [FAIT] La durée réelle d'un mouvement n'est pas garantie : les pattes sont suivies en boucle ouverte
  [@S04, §2.1 p. 10]. Les durées ont été mesurées sur nos robots (EXP-005).
- [FAIT] Le robot répond à la requête avant d'exécuter l'ordre [@S06, wifi.cpp l. 115-123] : l'ordinateur
  ne peut pas savoir quand un mouvement se termine (EXP-003). D'où l'ADR-006.
- Critères des tuteurs : synchronisé à l'œil, recalage sur le mouvement suivant ; **au moins une figure
  collective** (objectif O5, `docs/02`).

## Options envisagées

| Option | Principe | Avantages | Inconvénients | Source |
|---|---|---|---|---|
| **A. Script Python en dur** | La chorégraphie est écrite directement dans le code | Rapide à faire | Il faut modifier le code à chaque essai ; peu lisible ; difficile à décrire dans le rapport | — |
| **B1. Fichier YAML par étapes** (proposé le 2026-11-17) | Une suite d'étapes, l'étape suivante part quand tous les robots sont disponibles | Lisible ; vérifiable avant exécution | Suppose qu'on sait quand un robot a fini, ce qui est faux avec le firmware d'origine (EXP-003) ; pas de lien avec la musique | [@S17 ; @S15, résumé] |
| **B2. Fichier CSV calé sur les temps de la musique** (retenu) | Une ligne par mouvement : numéro du temps de la musique, robots, commande, `n` | Lisible et modifiable dans un tableur ; chaque mouvement tombe sur un temps ; vérifiable avant exécution | Il faut connaître la durée de chaque mouvement pour éviter les chevauchements | [@S17] ; ADR-006 |
| **C. Interface graphique** (frontend S07) | Composer la chorégraphie à la souris | Accessible à tous | Plus de développement ; hors délai | [@S07, frontend] |
| **D. Trajectoire stockée à bord** | Le robot joue sa séquence seul après un signal | Un seul instant à synchroniser | Pas de correction pendant la danse ; dérive des horloges [@S16, introduction] | [@S06, trajectory.h l. 21-30 ; @S27, §IV] |

## Décision

**Option B2** : la chorégraphie est le fichier `mix-musique/choregraphie.csv`, lu et joué par
`mix-musique/choregraphie.py` (écrit par Aïda), sur le mix produit par `mix_spiderdance.py`.

Format (séparateur `;`, une ligne par mouvement, `#` en début de ligne pour un commentaire). Extrait de
`choregraphie.csv` :

```text
temps;robots;commande;n;commentaire
1;tous;FORWARD;1;les 3 avancent ensemble
9;tous;BACKWARD;1;et reculent
33;vert;SAY_HELLO;1;We are the robots 1 (canon qui s'accumule)
41;rose;SAY_HELLO;1;We are the robots 2
65;vert;CRAB_LEFT;1;MIROIR : les côtés s'écartent
65;orange;CRAB_RIGHT;1;
65;rose;SAY_HELLO;1;le centre salue
```

- `temps` : numéro du temps de la musique, de 1 à 232, défini dans `carte_temps.csv` (instant de chaque
  temps du mix, produit par `mix_spiderdance.py`).
- `robots` : un nom (`vert`, `rose`, `orange`), plusieurs noms séparés par `+` (`vert+rose`), ou `tous`.
- `commande` : un nom de commande du firmware [@S06, wifi.cpp l. 130-214] ; `n` : nombre de répétitions.
- Les adresses des robots sont données au lancement (`--robot vert=<IP>`), jamais dans le fichier.

Règles d'exécution :

1. Un robot reçoit au plus un mouvement par ligne.
2. Les robots **non cités** dans une ligne ne reçoivent rien : ils restent immobiles. C'est ce qui permet
   les figures **en canon**, **en miroir** et **en vague**.
3. Chaque ligne est envoyée à l'instant de son temps, compté depuis le départ de la musique, avec 60 ms
   d'avance (`--avance-ms`). L'instant ne dépend pas de la fin du mouvement précédent (ADR-006).
4. Un fil d'envoi par robot : un robot lent à répondre ne retarde pas les autres.

**Vérifications avant exécution** (`python choregraphie.py --verifier`, idée T4 de `docs/03` §4.2,
inspirée de [@S17]) :

- chaque temps existe dans `carte_temps.csv` ;
- chaque commande existe ; `n` est un entier positif ; chaque robot cité est déclaré ;
- pour chaque robot, le mouvement précédent est fini avant le suivant : durée mesurée × `n` + pause de
  300 ms du firmware + marge de 100 ms ;
- **mode à blanc** (`--a-blanc`) : la musique joue et le terminal affiche chaque mouvement au moment où il
  serait envoyé, sans robot.

Chaque passage produit un journal `journal_choregraphie_<heure>.csv` (instant prévu, envoi, réponse,
statut), utilisé par les fiches EXP-003 et EXP-004.

## Justification

1. Un fichier de données se modifie, se relit et se décrit dans le rapport sans toucher au code ; il
   correspond à l'idée de bibliothèque de primitives enchaînées utilisée pour les drones [@S17 ; @S15,
   résumé].
2. Le format par temps de musique permet de placer chaque pas sur un temps, ce que le format par étapes
   ne permettait pas, et il rend inutile de savoir quand un robot a fini (ADR-006).
3. Il rend directement possible l'objectif O5 : canon, miroir et vague sont joués dans la chorégraphie
   du 14/12.
4. Le mode à blanc et `--verifier` ont permis de préparer la chorégraphie sans robot.

## Conséquences / risques

| Risque | Source | Parade |
|---|---|---|
| Durées encore estimées pour STAND, WINGS, SHURIKEN, SKATER, ZOUK | `choregraphie.py` (`ESTIMEES`) ; EXP-005 | Marge de 100 ms ; mesurer avant d'utiliser ces mouvements |
| Durées différentes avec le firmware v2 (plus courtes et plus dispersées) | EXP-005 | Les durées du fichier sont plus longues que les durées réelles : `--verifier` reste prudent |
| Les marches déplacent les robots ; ils ne savent pas où ils sont | [@S04, §2.1 p. 10] ; [@S05, §5.3 p. 26] | Compenser les marches (avant / arrière) ; espacer les robots |
| Collision entre robots | — | Espacer les robots ; tester chaque figure avec un seul robot (`--ignorer-absents`) |
| Limite de 60 commandes cumulées dans la trajectoire | [@S06, trajectory.h l. 45-47, 81-83] | Corrigée : `Trajectory::clear()` (EXP-003) |

## Sources

- [@S04, ch. 4 p. 15-16 et ch. 5 p. 17-18] Mouvements de base et avancés.
- [@S05, §5.3 p. 26] Retour à la pose de départ.
- [@S06, motion.h l. 88-126 ; wifi.cpp l. 98-124, 115-123 et 130-214 ; trajectory.h l. 21-30, 45-47, 81-83].
- [@S07, frontend] Interface (option écartée).
- [@S15, résumé] ; [@S17] Primitives de mouvement enchaînées (drones).
- [@S16, introduction] Dérive des horloges.
- [@S27, §IV] Trajectoire stockée à bord (option écartée).
- ADR-002, ADR-006 ; EXP-003, EXP-004, EXP-005 ; `docs/02-probleme-objectifs.md` (objectifs O4 et O5).
- Dépôt : `mix-musique/choregraphie.py`, `mix-musique/choregraphie.csv`, `mix-musique/mix_spiderdance.py`.
