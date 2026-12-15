# EXP-001 — Calibration des robots avec l'Arduino Nano RP2040 Connect

**Date** : du 2026-11-27 au 2026-12-09

**Robot(s) / SPIDER_ID** : PINK A (10), ORANGE A (4), FLUO GREEN B (15). YELLOW A (9) : pas encore calibré.

**Question testée / hypothèse** : chaque robot équipé d'une Arduino Nano RP2040 Connect peut-il être calibré à ± 5 mm de (100, 70, 42) et réussir le test de base et le test avancé [@S04, ch. 3-4] ? Le rapport de l'an dernier signale des tremblements et une calibration à reprendre avec cette carte [@S03, §6.8, §9.2].

## Protocole

### Matériel

- Robots : carte mère d'origine, Arduino Nano d'origine remplacée par une Arduino Nano RP2040 Connect (inventaire du 2026-11-22).
- 2 piles Li-Ion 3,7 V rechargées avant les mesures [@S04, ch. 1 p. 7].
- Mire de calibration, plots, règle et équerre [@S04, ch. 3 p. 13-14].
- Câble USB de données : avec un câble de charge seule, la carte s'allume mais aucun port n'apparaît (constaté le 2026-11-27).

### Logiciel

- Arduino IDE 2.3.11, carte « Arduino Nano RP2040 Connect ». Cœur « Arduino Mbed OS Nano Boards » 4.6.0 ; bibliothèques WiFiNINA 2.1.1, Servo 1.3.0, Arduino_SpiNINA 0.0.2 (relevé dans le journal de compilation du poste d'Eva). Versions des autres postes [À VÉRIFIER].
- Firmware de l'an dernier [@S06], modifié (détail dans docs/reproductibilite.md §3) :
  - spider_SEALK.ino : mode STANDALONE ; mapping des broches de [@S05, ch. 1 p. 8] ; en calibration, pose envoyée une seule fois ;
  - motors.h : un angle n'est envoyé au servomoteur que s'il a changé ;
  - corrections.h : limites des couvercles des boîtes [@S05, ex. 3 p. 22], un bloc par SPIDER_ID.
- Outils écrits par nous : test_mapping.ino (un servomoteur à la fois), test_maintien.ino (pose fixe envoyée une seule fois, sans le reste du firmware).

### Étapes

1. Câblage : test_mapping.ino, robot sur les plots. Chaque servomoteur bouge seul de 10°, dans l'ordre R2, R1, L1, L2 et hanche, fémur, tibia. On vérifie que l'articulation qui bouge est la bonne.
2. Mesure de l'erreur : CALIBRATION actif, VERIFY commenté (corrections neutres, pas de limites [@S06, corrections.h l. 44-58]). Robot posé sur la mire, mesure après stabilisation des pattes (environ 30 s). Point mesuré : milieu du bout du tibia. x et y lus sur la grille au pied d'une équerre posée debout contre ce point ; z = hauteur de ce point au-dessus de la feuille. Deux séries, en reposant le robot entre les deux, puis moyenne.
3. Report : la moyenne remplace corrections[] du bloc du robot, dans l'ordre R2, R1, L1, L2 [@S04, ch. 3 p. 14].
4. Vérification : CALIBRATION et VERIFY actifs. Chaque pointe doit être à ± 5 mm de (100, 70, 42) [@S04, ch. 3 p. 14].
5. Ajustement (méthode de l'équipe, non prévue par [@S04]) : pour une patte hors tolérance, on calcule avec les formules du code [@S06, kinematics.cpp] la mesure « équivalente » qui annule l'écart restant. Si deux essais encadrent la cible, on interpole entre eux.
6. Tests : CALIBRATION et VERIFY commentés. Test de base, puis test avancé [@S04, ch. 4 p. 15-16], d'abord sur les plots, puis au sol dans un espace dégagé.

## Résultats bruts

### PINK A (SPIDER_ID 10) — Rachel

Câblage : un premier contrôle à l'œil (quatre pattes dans une pose comparable) ne suffit pas : en pose de calibration, R2 et L2 reçoivent les mêmes angles, comme R1 et L1 [@S06, body.h l. 25-42], donc une inversion entre elles serait invisible. Le test servo par servo (test_mapping.ino) a confirmé le mapping de [@S05, ch. 1 p. 8] pour les 12 servomoteurs.

Mesures en corrections neutres (x, y, z en mm) :

| Série | R2 | R1 | L1 | L2 | Remarque |
|---|---|---|---|---|---|
| A | 106, 85, 33 | 118, 68, 30 | 123, 69, 47 | 122, 65, 39 | Rejetée : x et y pris sur deux coins différents du bout de la patte |
| B | 92, 68, 33 | 98, 74, 30 | 98, 68, 47 | 107, 57, 39 | x, y remesurés au milieu du bout ; z de la série A |
| C (2026-12-06) | 108, 68, 25 | 103, 57, 8 | 108, 82, 50 | 120, 55, 42 | R1 en à-coups pendant la mesure |
| D (2026-12-06) | 107, 72, 23 | 106, 56, 10 | 103, 90, 50 | 113, 57, 42 | Pattes stables (pose envoyée une seule fois) |

Vérifications (x, y, z en mm ; cible 100, 70, 42) :

| Essai | Corrections utilisées | R2 | R1 | L1 | L2 |
|---|---|---|---|---|---|
| 1 | Série B | 108, 68, 31 | 113, 44, 23 | 108, 82, 44 | 107, 77, 46 |
| 2 | Moyenne C + D | 91, 80, 23 | 100, 70, 40 | 87, 66, 40 | 97, 77, 40 |
| 3 | L1 et L2 ajustées | 90, 77, 27 | 103, 67, 42 | 110, 72, 40 | 104, 67, 41 |
| 4 | L1 interpolée | 93, 75, 25 | 100, 73, 41 | 104, 72, 38 | 107, 63, 41 |

Corrections finales : R2 {107.5, 70, 24} ; R1 {104.5, 56.5, 9} ; L1 {98.8, 84.1, 49.8} ; L2 {114.4, 63.7, 39.7}.

Tests (2026-12-07) :

- Test de base : réussi. Le robot se lève, fait 5 pas en avant, tourne 4 fois à gauche, fait 4 pas en arrière, tourne 5 fois à droite et s'assoit. Il ne revient pas à son point de départ, ce qui est attendu (bilan : un pas en avant et un cran de rotation à droite). Petits tremblements, jugés négligeables.
- Test avancé : réussi.

### ORANGE A (SPIDER_ID 4) — Eva

Corrections dans le dépôt (commit du 2026-12-07) : R2 {76.5, 75, 36} ; R1 {78.5, 71, 26} ; L1 {88.5, 72.5, 27} ; L2 {81, 76, 40}. Commentaire associé : « itération 5, moyenne de 5 estimations, à revérifier à ± 5 mm ».

Méthode de mesure (Eva) : x et y lus sur la mire, z à la règle, sans équerre. Point de la patte mesuré et délai avant mesure : non notés. C'est un écart au protocole (étape 2), qui prévoit une équerre.

Particularité du déroulé : la calibration d'ORANGE A a d'abord été faite par essais successifs (quatre jeux de corrections testés et mesurés en mode VERIFY), avant que le guide de calibration ne soit appliqué (corrections neutres). Une seule série en corrections neutres a été mesurée, au lieu de deux : la moyenne de deux séries du protocole n'a donc pas été faite. Les corrections finales viennent d'une moyenne de 5 estimations calculées avec les formules du code [@S06, kinematics.cpp], à partir des mesures ci-dessous.

Mesures en corrections neutres (x, y, z en mm), série unique :

| Série | R2 | R1 | L1 | L2 | Remarque |
|---|---|---|---|---|---|
| 1 | 75, 90, 38 | 80, 73, 30 | 98, 65, 30 | 83, 77, 40 | Une seule série. R2 y = 90 douteux : écart de 14 mm avec l'estimation obtenue par calcul (76) |

Vérifications (x, y, z en mm ; cible 100, 70, 42), dans l'ordre chronologique :

| Essai | Corrections utilisées | R2 | R1 | L1 | L2 |
|---|---|---|---|---|---|
| 1 | Premières mesures | 70, 90, 35 | 75, 85, 26 | 107, 70, 25 | 85, 90, 46 |
| 2 | Essai 1 | 100, 50, 40 | 103, 60, 44 | 83, 74, 42 | 90, 60, 40 |
| 3 | Essai 2 ajusté | 115, 75, 50 | 100, 60, 38 | 93, 73, 42 | 100, 55, 35 |
| 4 | Itération 3 | 92, 70, 40 | 104, 65, 40 | 104, 53, 43 | 115, 73, 38 |
| 5 | Itération 5 (dépôt) | 92, 75, 50 | 100, 63, 40 | 92, 75, 40 | 100, 70, 40 |

Écarts de l'essai 5 par rapport à (100, 70, 42), en x, y, z : R2 −8, +5, +8 ; R1 0, −7, −2 ; L1 −8, +5, −2 ; L2 0, 0, −2. Seule L2 est dans la tolérance de ± 5 mm. R1 la dépasse de 2 mm sur y. R2 et L1 sont à 8 mm sur x. Le z = 50 de R2 est incohérent avec les autres mesures de cette patte (35 à 40) : probable erreur de lecture [À VÉRIFIER].

Itération 6 (2026-12-07), non vérifiée : R2 {75.5, 75.5, 37} ; R1 {78.5, 70, 25.5} ; L1 {87, 73, 26.5} ; L2 inchangée. Écart de 1 à 2 mm avec l'itération 5, donc sans effet mesurable au regard de la précision de la mesure.

Wi-Fi : robot téléversé en mode WIFI avec le partage de connexion d'un iPhone. Le 2026-12-09 à 14 h 20, le moniteur série restait sur « Connecting to WiFi ». Après activation de l'option « Maximiser la compatibilité » du partage de connexion (2,4 GHz), première connexion réussie le même jour entre 14 h 50 et 15 h 28 : `GET /api/health` répond, SIT, STAND et FORWARD sont acceptés. [HYPOTHÈSE] Le module Wi-Fi de la carte ne se connecte qu'en 2,4 GHz [À VÉRIFIER dans la documentation du module u-blox NINA-W102].

Alimentation (2026-12-09) : tremblements plus forts avec des piles peu chargées, réduits après recharge.

Tests de base et avancé [@S04, ch. 4 p. 15-16] : faits (date non notée). D'après Eva, le robot « a bien tenu » et était « un peu décalé » à la fin ; la dérive n'a pas été chiffrée et le support (plots ou sol) n'est pas noté.

### FLUO GREEN B (SPIDER_ID 15) — Clara

Corrections dans le dépôt (commit du 2026-12-07) : R2 {100, 66, 30} ; R1 {99, 73, 40} ; L1 {102, 79, 30} ; L2 {98, 85, 40}. Ce sont les mesures de la série 2 ci-dessous, relevées en corrections neutres (CALIBRATION actif, VERIFY commenté), et non une vérification.
Limites min/max : valeurs du couvercle de la boîte, identiques à celles de corrections.h (inventaire du 2026-11-22), non modifiées.

Méthode de mesure : [À COMPLÉTER par Clara : équerre ou règle, point de la patte mesuré, délai de stabilisation ; Aïda ne s'en souvient pas]. Écarts au protocole : les corrections finales sont la série 2 seule, et non la moyenne des deux séries ; le test de câblage (test_mapping.ino) n'est pas documenté pour ce robot [À COMPLÉTER].

Mesures en corrections neutres (x, y, z en mm) :

| Série | R2 | R1 | L1 | L2 | Remarque |
|---|---|---|---|---|---|
| 1 (2026-12-07) | 105, 65, 30 | 98, 75, 40 | 100, 89, 30 | 111, 81, 36 | Pattes relevées sous les noms R1 à R4 puis converties ; l'attribution de R1 (arrière droite) a été déduite par élimination |
| 2 (2026-12-07, après l'essai de vérification 1) | 100, 66, 30 | 99, 73, 40 | 102, 79, 30 | 98, 85, 40 | Retenue comme corrections finales |

Vérifications (x, y, z en mm ; cible 100, 70, 42) :

| Essai | Corrections utilisées | R2 | R1 | L1 | L2 |
|---|---|---|---|---|---|
| 1 | Série 1 | 78, 90, 35 puis 80, 88, 35 (remesurée) | 105, 55, 40 puis 105, 58, 40 (remesurée) | 98, 68, 35 | 104, 73, 35 |
| 2a | Série 2 | 93, 76, 35 | 103, 60, 35 | 93, 84, 40 | 112, 67, 40 |
| 2b | Série 2, robot éteint puis rallumé, sans retéléverser | 93, 76, 35 | 103, 62, 35 | 94, 78, 40 | 108, 70, 40 |

Écarts de l'essai 2b par rapport à (100, 70, 42), en x, y, z : R2 −7, +6, −7 ; R1 +3, −8, −7 ; L1 −6, +8, −2 ; L2 +8, 0, −2. Aucune patte n'est à ± 5 mm ; écart maximal : 8 mm.

Tests (2026-12-07) :

- Trajectoire du dépôt (branche dev, démo « JPO DANCE » : mouvements de base et avancés, avec d'autres nombres de répétitions que dans [@S04, ch. 4 p. 15-16]) : fonctionne (déclaré par Clara). Le test de base de [@S04] tel quel n'a pas été joué.
- Sur les plots ou au sol ; tremblements ou à-coups ; dérive en marche : [À COMPLÉTER par Clara].
- Alimentation : le vert se fige ou redémarre en plein mouvement avec une batterie faible (observé les 12 et
  13/12 par Aïda, EXP-003).

## Analyse

### Précision de la mesure

Avec les mêmes corrections, L2 de PINK A a été mesurée à (104, 67, 41) puis à (107, 63, 41) : 3 à 4 mm d'écart sans rien changer au robot.
Entre les séries C et D, L1 et L2 varient de 7 à 8 mm, R2 et R1 de 3 à 4 mm.
La précision de la méthode (équerre et lecture de la grille) est donc du même ordre que la tolérance de ± 5 mm. Un écart de 1 ou 2 mm au-delà de la tolérance peut venir de la mesure.

### R2 de PINK A hors tolérance

La pointe reste entre 23 et 27 mm de haut, quelles que soient les corrections.
D'après les formules du code, il faudrait commander le fémur à environ −4°, sous sa limite basse de 5°. Le garde-fou l'en empêche [@S06, motors.h l. 82-101].
En pose de calibration, le fémur de R2 est visiblement plus bas que celui de L2, qui reçoit la même consigne.
Hypothèse : palonnier du fémur monté avec un cran de décalage [HYPOTHÈSE]. [@S04, ch. 3 p. 14] prévoit, en cas d'échec de la vérification, de revenir à la position neutre du montage et de tester un autre cran.
Décision des tuteurs (2026-12-06) : écart jugé faible, continuer sans remontage.

### À-coups des hanches avec le firmware

Des à-coups apparaissent sur la hanche de R1, parfois de R2, uniquement avec le firmware [@S06].

| Essai | Résultat |
|---|---|
| Mécanique de R1 (vis du palonnier, jeu, câbles) | Normale |
| Répétabilité de R1 (robot reposé plusieurs fois) | Même position à peu près |
| test_mapping.ino | Pas d'à-coups |
| motors.h : angle envoyé seulement s'il change | À-coups encore présents |
| test_maintien.ino : mêmes angles que le firmware, envoyés une fois | Aucun à-coup |
| Pose de calibration envoyée une seule fois au lieu de chaque seconde | Quelques à-coups (R2 puis R1), puis plus rien |

Le servomoteur et la carte ne sont pas en cause : la cause est dans le firmware, mais elle n'est pas identifiée. motors.h contient une ligne commentée vers une autre bibliothèque de servomoteurs pour le RP2040 (RP2040_ISR_Servo) [@S06, motors.h l. 4] : l'an dernier, ce problème a peut-être déjà été rencontré [HYPOTHÈSE].

### ORANGE A : des écarts qui viennent surtout de la mesure

- D'un essai à l'autre, avec des corrections presque identiques, une même patte varie de 5 à 8 mm, plus que les 3 à 4 mm observés sur PINK A.
- Les estimations par calcul se stabilisent (variation de 1 à 2 mm entre les itérations 4, 5 et 6) : les écarts restants viennent donc probablement de la lecture à l'équerre plus que des corrections [HYPOTHÈSE].

### FLUO GREEN B : des corrections qui ne rapprochent pas toutes les pattes de la cible

- **Pattes gauches : amélioration.** Sans correction (série 2), L2 est à (−2, +15, −2) de la cible et L1 à (+2, +9, −12). Avec les corrections (essai 2b), L2 passe à (+8, 0, −2) et L1 à (−6, +8, −2). L1 et L2 ne sont pas à ± 5 mm, mais le z de L1 est corrigé.
- **Pattes droites : pas d'amélioration.** R1 était déjà à ± 5 mm sans correction ((99, 73, 40), soit −1, +3, −2) et en sort avec les corrections ((103, 62, 35), soit +3, −8, −7). R2 passe de (100, 66, 30) à (93, 76, 35) : elle reste hors tolérance.
- **Biais sur z.** R2 et R1 sont à z = 35, soit 7 mm sous la cible de 42, après correction comme avant (30 et 40). La plupart des z relevés tombent sur 30, 35 ou 40 mm : la lecture de z est peut-être faite à 5 mm près [HYPOTHÈSE]. Le code contient un commentaire « TODO -12 on Z don't know why » dans `computeError` [@S06, kinematics.h]. Le lien n'est pas établi.
- **Répétabilité.** Entre les séries neutres 1 et 2, l'écart par axe atteint 2 mm (R1), 5 mm (R2), 10 mm (L1) et 13 mm (L2). Entre deux démarrages avec les mêmes corrections (essais 2a et 2b), il est de 0 mm (R2), 2 mm (R1), 4 mm (L2) et 6 mm (L1). La mesure de L1 et L2 est donc peu reproductible, comme les 7 à 8 mm observés sur PINK A.
- **Fémurs de L1 et de L2 au bord de leur plage.** D'après les formules du code (calcul, non mesuré), la consigne de fémur de L2 vaut environ 3,9° pour un minimum de 5°, et celle de L1 environ 175,4° pour un maximum de 175°. Le garde-fou [@S06, motors.h l. 82-101] écrête donc d'environ 1° (L2) et 0,4° (L1), soit au plus 2 mm au bout de la patte. Cela expliquerait au plus une petite part de l'écart de z.
- **Modèle.** Les mesures de vérification de R1 et de R2 ne sont pas prédites par les formules du code, même en essayant toutes les attributions possibles des corrections aux pattes et le signe inversé de la correction. La cause n'est pas identifiée.
- **Ajustement de l'équipe (étape 5), non appliqué.** À partir de l'essai de vérification 1, le calcul donne les mesures « équivalentes » R2 (85, 84, 23), R1 (104, 63, 38), L1 (98, 86, 23) et L2 (114, 83, 27). La série 2, remesurée ensuite, n'a pas retrouvé ces valeurs pour R2 et R1 (R2 (100, 66, 30), R1 (99, 73, 40)), donc l'ajustement n'a pas été utilisé.

## Conclusion

PINK A : calibrée avec réserves. R1 et L1 dans la tolérance, L2 à la limite (écart du même ordre que la précision de mesure), R2 hors tolérance mais acceptée par les tuteurs. Tests de base et avancé réussis.

ORANGE A : calibré avec réserves. L2 dans la tolérance, R1 presque (2 mm au-delà sur y), R2 et L1 hors tolérance (8 mm sur x), avec une seule série en corrections neutres et une mesure sans équerre. Tests de base et avancé faits : le robot tient, avec une petite dérive non chiffrée. Il a joué la chorégraphie complète du 14/12 sans ordre perdu (EXP-004).

FLUO GREEN B : ± 5 mm non atteint sur les quatre pattes (écart maximal de 8 mm après vérification, z à −7 mm sur R2 et R1). Le résultat est reproductible après redémarrage (0 à 6 mm). La trajectoire du dépôt est jouée sans problème déclaré. Décision à prendre avec Rachel et les tuteurs : accepter les écarts ou tester un autre cran [@S04, ch. 3 p. 14].

YELLOW A : non commencé.

## Suite

- ORANGE A : si le temps le permet, mesurer une deuxième série en corrections neutres avec l'équerre et vérifier l'itération 6, de préférence à deux personnes ; chiffrer la dérive du test de base.
- YELLOW A : calibration complète.
- FLUO GREEN B : jouer le test de base de [@S04, ch. 4 p. 15-16] tel quel au sol, relever dérive et tremblements, puis décider avec les tuteurs ; relever z avec une méthode plus fine que 5 mm.
- À-coups : vérifier s'ils apparaissent pendant la danse. Piste possible : une autre bibliothèque de servomoteurs pour le RP2040 [HYPOTHÈSE].
- R2 de PINK A : remonter le palonnier d'un cran [@S04, ch. 3 p. 14] seulement si l'écart gêne la chorégraphie.
- Mesure : une méthode plus précise que l'équerre réduirait le besoin d'ajustements successifs.
- Wi-Fi : avec un partage de connexion iPhone, activer « Maximiser la compatibilité » avant de téléverser (à reporter dans docs/reproductibilite.md).

## Sources

[@S03, §6.8, §9.2] ; [@S04, ch. 1 p. 7, ch. 3 p. 13-14, ch. 4 p. 15-16] ; [@S05, ch. 1 p. 8, ex. 3 p. 22] ; [@S06, body.h, corrections.h, kinematics.cpp, kinematics.h, motors.h, spider_SEALK.ino].