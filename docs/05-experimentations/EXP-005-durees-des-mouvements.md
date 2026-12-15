# EXP-005 — Durée de chaque mouvement, sur chaque robot

**Date** : 2026-12-12 (vert : deux séries, fichier ajouté à 14 h 00 ; orange : 14 h 27 ; rose : 14 h 45) ;
2026-12-14 avec le firmware v2 (vert : 18 h 11 ; rose : 18 h 14 ; orange : 18 h 20 à 18 h 58)
**Robot(s) / SPIDER_ID** : FLUO GREEN B (15, vert), ORANGE A (4, orange), PINK A (10, rose)
**Question testée / hypothèse** : un même ordre dure-t-il le même temps sur tous les robots ? Les durées
servent à vérifier qu'aucun mouvement ne chevauche le suivant (ADR-006). Les pattes étant suivies en
boucle ouverte, la durée réelle n'est pas connue à l'avance [@S04, §2.1 p. 10].

## Protocole

### Matériel et logiciel

- Robots calibrés (EXP-001), mode WIFI. Firmware S06 modifié par Aïda (commit `12da284`) : `body.h`
  chronomètre chaque commande ; route `GET /api/timing` qui renvoie `move_ms` (mouvement seul) et
  `total_ms` (mouvement + pause de 300 ms).
- Outil : `mesure_mouvements.py` (Aïda). Aucun câble USB : tout passe par le Wi-Fi.

### Étapes

1. `python mesure_mouvements.py --ip <IP> --spider-id <ID>` (options `--depuis`, `--seulement`).
2. Pour chaque commande, le script envoie l'ordre avec `n = 1`, attend la fin, lit `/api/timing`.
   Plusieurs essais par commande.
3. Résultats ajoutés à `docs/05-experimentations/mesures_spider<ID>.csv`
   (`spider_id;commande;n;essai;move_ms;total_ms`).

## Résultats bruts

Fichiers : `mesures_spider4.csv`, `mesures_spider10.csv`, `mesures_spider15.csv`.

`total_ms` médian (mouvement + 300 ms), en ms. Vert : série 2 (lignes 114 à 224 du fichier).

| Mouvement | Rose (10) | Orange (4) | Vert (15) série 2 | Écart | Vert série 1 |
|---|---|---|---|---|---|
| FLEX | 690 | 689 | 687 | 3 | 647 |
| FORWARD | 2 189 | 2 186 | 2 184 | 5 | 2 024 |
| BACKWARD | 2 191 | 2 188 | 2 185 | 6 | 2 023 |
| CRAB_LEFT | 2 194 | 2 193 | 2 190 | 4 | 2 048 |
| CRAB_RIGHT | 2 184 | 2 192 | 2 189 | 8 | 2 045 |
| SAY_HELLO | 2 300 | 2 307 | 2 298 | 9 | 2 082 |
| RAVE | 5 944 | 5 948 | 5 953 | 9 | 5 533 |

Nombre d'essais : rose et orange 3 par mouvement ; vert série 2 : 5 à 10 ; vert série 1 : 5 à 10.

### Firmware du 12/12 : mouvements mesurés sur le vert seulement

`move_ms` médian, série 2 : TURN_LEFT 4 561, TURN_RIGHT 4 565,
APPLAUD_WAVE 869, APPLAUD_SYM 448, TAP_LEG 357, SPUTNIK 1 419, SCRATCH 2 072, SIT 3, STAND 2.
WINGS, SHURIKEN, SKATER et ZOUK n'ont été mesurés qu'en série 1 (2 167, 4 248, 997, 1 127).

Dispersion : sur une même série, les essais d'un mouvement varient de moins de 25 ms (ex. RAVE série 2 :
5 631 à 5 655 ms de `move_ms`), sauf le premier SIT de chaque série (jusqu'à 194 ms d'écart).

### Firmware v2 (écoute pendant le mouvement, commit `4c43219`), 2026-12-14

Fichiers : `mesures_spider10_firmwarev2.csv` (rose), `mesures_spider4_firmwarev2.csv` (orange, 18 h 20 à
18 h 58, 15 essais), `mesures_spider15_firmwarev2.csv` (vert, lignes de 18 h 11 à 18 h 17). Même outil, même
procédure.

`move_ms` médian (sans la pause de 300 ms), en ms, 5 essais par mouvement ; entre parenthèses, l'écart
entre l'essai le plus court et le plus long.

| Mouvement | 12/12 (`DUREES_MS`) | Rose v2 | Orange v2 | Vert v2 | Écart v2 |
|---|---|---|---|---|---|
| FLEX | 388 | 354 (12) | 354 (8) | 349 (2) | 5 |
| FORWARD | 1 887 | 1 701 (55) | 1 686 (60) | 1 670 (15) | 31 |
| CRAB_LEFT | 1 891 | 1 717 (20) | 1 697 (18) | 1 667 (26) | 50 |
| SAY_HELLO | 2 001 | 1 797 (61) | 1 789 (64) | 1 764 (11) | 33 |
| TURN_LEFT | 4 560 | 4 067 (202) | 4 018 (135) | 3 961 (70) | 106 |
| RAVE | 5 646 | 4 902 (196) | 4 941 (168) | 4 861 (106) | 80 |
| SPUTNIK | 1 420 | 1 261 (78) | 1 239 (91) | 1 212 (12) | 49 |
| WINGS | estimé 2 350 | 2 021 (139) | 2 024 (100) | 2 033 (86) | 12 |
| SHURIKEN | estimé 4 600 | 3 914 (33) | — | 3 879 (36) | 35 |
| SKATER | estimé 1 100 | 1 052 (19) | — | 1 021 (16) | 31 |
| ZOUK | estimé 1 250 | 1 148 (42) | — | 1 140 (23) | 8 |

Orange : 5 essais par mouvement sur la plupart des lignes, 3 séries interrompues (reprises autour de
WINGS et SPUTNIK, 3e série arrêtée pendant SPUTNIK à 18 h 58, observation d'Aïda) ; SHURIKEN, SKATER et
ZOUK non atteints. STAND depuis la position assise : toujours non mesuré (STAND fait robot déjà debout).

Lignes du vert à 15 h 42 (même fichier) : CRAB_LEFT et CRAB_RIGHT seulement, 30 essais, 1 880 à 1 896 ms,
soit les valeurs du 12/12. Antérieures au commit v2 (17 h 27) : non comptées dans le v2.

## Analyse

- [FAIT] Avec le même firmware, les trois robots font le même mouvement à **9 ms près** au plus.
- [FAIT] La série 1 du vert (12/12, 12 h 57 à 13 h 03) est **6 à 9 % plus rapide** que les autres robots
  (411 ms de moins sur un RAVE ; 7 à 12 % sur `move_ms` seul), puis la série 2 du même robot (13 h 12 à
  13 h 19) rejoint les autres. Aïda n'a rien téléversé entre les deux séries ; les commits du firmware
  datent de 14 h 00 et 14 h 12, après les deux séries. Cause non identifiée ; série 1 exclue.
- `STAND` et `SIT` durent quelques millisecondes en `move_ms` : `[HYPOTHÈSE]` le robot est déjà dans la
  pose demandée, donc il n'y a presque rien à faire. La durée réelle de STAND depuis la position assise
  n'est pas mesurée (`choregraphie.py` l'estime à 500 ms).
- [FAIT] Avec le firmware v2, les mouvements mesurés sont **9 à 14 % plus courts** qu'au 12/12 (FORWARD
  1 670 à 1 701 ms au lieu de 1 887 ; RAVE 4 861 à 4 941 au lieu de 5 646), sur les 3 robots, et plus
  dispersés d'un essai à l'autre (jusqu'à 260 ms sur TURN_RIGHT, contre une quinzaine de ms avant). L'écart
  entre robots passe de 9 ms au plus à 5 à 106 ms selon le mouvement (30 à 50 ms le plus souvent).
- `[HYPOTHÈSE]` Explication par la lecture du code (`legcontroller.h`, `process_orders`) : à chaque tour
  de boucle, le temps écoulé est mesuré **avant** la pause de 500 µs et **avant** `runIdleHook()`, puis
  passé à `execute_orders`, qui avance les pattes d'autant. Le temps passé dans `runIdleHook()` est donc
  compté comme du temps de mouvement : la patte « rattrape » ce temps d'un coup. Or ce crochet vérifie le
  Wi-Fi toutes les 20 ms, même sans requête. Si chaque vérification prend 1 à 2 ms (échange avec le module
  Wi-Fi, non mesuré), les pattes avancent 5 à 10 % plus vite que prévu, en permanence. Une requête lue
  pendant un mouvement (par exemple `/api/timing`, que `mesure_mouvements.py` interroge toutes les 0,5 s)
  ajoute un saut plus grand, ce qui expliquerait la dispersion. Dans l'ancien code, le temps de calcul
  n'était pas compté, ce qui rendait les mouvements un peu plus lents que la vitesse prévue.
- `[HYPOTHÈSE]` L'effet existerait donc aussi pendant la chorégraphie. Indice faible sur la vidéo du 14/12 :
  les RAVE semblent finir 0,4 à 0,8 s avant la durée du 12/12, ce qui va dans le sens des durées v2 ; la
  fin d'un mouvement est mal repérée par l'outil, donc ce n'est pas une mesure.
- Série du vert à 15 h 42 : valeurs du 12/12. D'après Aïda, ces lignes datent d'avant le commit v2
  (17 h 27) : le vert avait probablement encore l'ancien firmware à ce moment. `[À VÉRIFIER : version
  téléversée sur chaque robot pour le passage de 12 h 43]`
- Conséquences : les durées de `choregraphie.py` (mesures du 12/12) sont plus longues que les durées
  réelles en v2, donc `--verifier` reste prudent (pas de chevauchement manqué). Mais un ordre reçu pendant
  un mouvement peut faire sauter les pattes en avant : à éviter, ce que fait déjà l'horaire avec sa marge.
- Correction possible du firmware, **non testée** : appeler `runIdleHook()` avant de relancer le chrono,
  pour que le temps de lecture du Wi-Fi ne soit pas compté :
  ```cpp
  while (!execute_orders(micros() - mtime)) {
    runIdleHook();
    mtime = micros();
    delayMicroseconds(500);
  }
  ```
  La patte s'arrêterait alors pendant la lecture au lieu de sauter. À ne pas téléverser avant la
  soutenance sans avoir rejoué la chorégraphie.
- Conséquence (ADR-006) : sans horaire commun, un écart comme celui de la série 1 s'ajouterait à chaque
  pas ; avec l'horaire absolu, chaque pas repart à l'heure.

## Conclusion

Hypothèse « même ordre, même durée » : **validée à 9 ms près** avec le firmware du 12/12 ; la série 1 du vert
montre pourtant qu'un même robot, sans changement de code, peut varier de 6 à 9 % (cause non trouvée). Avec
le firmware v2, les durées mesurées sont 9 à 14 % plus courtes sur les 3 robots et plus dispersées (écarts
entre robots jusqu'à 106 ms), probablement parce que le temps de lecture du Wi-Fi est compté comme du temps
de mouvement `[HYPOTHÈSE]`. C'est une raison de plus de lancer chaque pas à un instant fixe (ADR-006).

## Suite

- **Avant la soutenance : ne rien changer.** Les durées de `DUREES_MS` (12/12) sont plus longues que les
  durées v2 : `--verifier` reste prudent, et la chorégraphie a été jouée ainsi sans erreur.
- Ensuite : tester la correction du firmware ci-dessus ; remesurer en lisant `/api/timing` une seule fois
  après la fin du mouvement ; si les durées reviennent aux valeurs du 12/12, l'hypothèse est confirmée.
  Mettre alors à jour `DUREES_MS` avec les durées de la version retenue (WINGS, SHURIKEN, SKATER, ZOUK et
  STAND depuis assis sont encore estimés).
- Mesurer rose et orange sur tous les mouvements (actuellement 8 commandes).
- Si possible, chercher la cause de la série 1 du vert (batterie ? température ?).

## Sources

- [@S04, §2.1 p. 10] Boucle ouverte.
- Dépôt : `mesure_mouvements.py`, commit `12da284`, `mix-musique/choregraphie.py` (`DUREES_MS`).
- Données : `mesures_spider4.csv`, `mesures_spider10.csv`, `mesures_spider15.csv`,
  `mesures_spider10_firmwarev2.csv`, `mesures_spider4_firmwarev2.csv`, `mesures_spider15_firmwarev2.csv`.
- Réponses d'Aïda (2026-12-14).
- Code : `spider_SEALK/legcontroller.h` (`process_orders`, `runIdleHook`), commit `4c43219`.
