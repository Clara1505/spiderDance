# Guide de calibration d'un robot (issue M1, EXP-001)

> **Statut** : v1.0, rédigé après la calibration de PINK A
> **Date** : 2026-12-07
> **Citations** : `[@ID, localisation]`, clés définies dans `docs/sources.bib`

Ce guide reprend la procédure de [@S04, ch. 3-4] avec ce que nous avons appris sur PINK A. Compter environ
1 h 30 par robot.

| Robot | `SPIDER_ID` | Membre |
|---|---|---|
| ORANGE A | 4 | Eva |
| YELLOW A | 9 | Aïda |
| PINK A | 10 | Rachel (fait) |
| FLUO GREEN B | 15 | Clara |

## Sécurité, à chaque manipulation

- Ne jamais téléverser robot allumé [@S04, ch. 1 p. 7 ; @S05, ch. 1 p. 8].
- Robot allumé et relié au câble : posé sur les plots, pattes en l'air [@S05, ch. 1 p. 8].
- Tests de marche dans un espace dégagé, sans obstacles ni trous [@S04, ch. 4 p. 15].
- Main sur l'interrupteur au premier allumage : éteindre au moindre mouvement anormal.

## 1. Préparer

1. Récupérer la branche `dev` du dépôt.
2. Arduino IDE, carte « Arduino Nano RP2040 Connect », port sélectionné dans Outils → Port.
3. Utiliser un câble USB **de données**. Avec un câble de charge seule, la carte s'allume mais aucun port
   n'apparaît.

## 2. Vérifier le câblage des servomoteurs

1. Ouvrir `spider_SEALK/outils/test_mapping/test_mapping.ino` et décommenter la ligne `#define ROBOT` de son robot.
2. Robot éteint : téléverser, débrancher le câble.
3. Robot sur les plots, l'allumer. Il prend une pose fixe, puis bouge **un servomoteur à la fois**, en boucle.
4. Ordre attendu (l'avant du robot est le côté du port USB [@S04, ch. 1 p. 7]) : avant droite (R2) hanche,
   fémur, tibia ; puis arrière droite (R1) ; avant gauche (L1) ; arrière gauche (L2).

Si l'ordre n'est pas celui-ci : s'arrêter et prévenir l'équipe avant d'aller plus loin.

## 3. Mesurer l'erreur du robot (corrections neutres)

1. Dans `spider_SEALK/corrections.h` : décommenter son `#define SPIDER_ID` et `#define CALIBRATION 1`.
   Laisser `VERIFY` commenté. Dans ce mode, les limites des servomoteurs ne s'appliquent pas
   [@S06, corrections.h l. 44-58].
2. Robot éteint : téléverser `spider_SEALK`, débrancher le câble.
3. Allumer, poser le robot sur le contour de la mire, avant du bon côté, chaque patte au-dessus de sa grille.
4. **Attendre environ 30 s que plus rien ne bouge** : des à-coups de hanche peuvent apparaître au début.
5. Pour chaque patte, mesurer le **milieu du bout du tibia** (même point pour les quatre pattes) :
   - x et y : poser une équerre debout sur la feuille contre ce point, marquer le pied de l'équerre, lire la
     grille ;
   - z : hauteur de ce point au-dessus de la feuille.
6. Éteindre, reposer le robot, rallumer, attendre, et faire une **deuxième série**.

| Patte | Série 1 (x, y, z) | Série 2 (x, y, z) | Moyenne |
|---|---|---|---|
| R2 | | | |
| R1 | | | |
| L1 | | | |
| L2 | | | |

Si les deux séries d'une patte diffèrent de plus de 5 mm, refaire une troisième série.

## 4. Reporter les mesures

Dans le bloc de son `SPIDER_ID` de `corrections.h`, remplacer les quatre lignes de `corrections[]` par les
moyennes, dans l'ordre R2, R1, L1, L2. Les décimales sont acceptées (ex. `{ 104.5, 56.5, 9 }`).

## 5. Vérifier

1. Décommenter `#define VERIFY 1` (garder `CALIBRATION`).
2. Robot éteint : téléverser. Allumer sur la mire, attendre que tout soit stable.
3. Mesurer les quatre pointes. Chacune doit être à ± 5 mm de (100, 70, 42) [@S04, ch. 3 p. 14].

Une patte hors tolérance : noter sa mesure et demander un ajustement (méthode de EXP-001), ou refaire
l'étape 3 pour cette patte. Une mesure varie de 3 à 4 mm d'une fois à l'autre : un écart de 1 ou 2 mm au-delà
de la tolérance peut venir de la mesure.

## 6. Tests de base et avancé

1. Commenter `CALIBRATION` et `VERIFY` : mode normal [@S04, ch. 3 p. 14].
2. `trajectory.cpp` contient le test de base [@S04, ch. 4 p. 15]. Robot éteint : téléverser.
3. Un passage sur les plots, puis un passage au sol. La séquence tourne en boucle : éteindre après un passage.
   Le robot ne revient pas à son point de départ, c'est normal.
4. Test avancé [@S04, ch. 4 p. 15-16] : remplacer **en local** le contenu de `Trajectory::setup()` par :

```cpp
  stand(0);
  crab_step_left(3);
  crab_step_right(3);
  rave(4, 0, 0);
  flex(4, 0, 0);
  say_hello(4, 0, 0, 0);
  applaud_sym(5, 0, 0);
  applaud_wave(5, 0, 0);
  tap_leg(5, 0, 0, 0);
  sputnik(2000);
  scratch(2000);
  pls(2000);
  bolting(1000, 0);
  wings(5, 0, 0);
  sit(0);
```

## 7. Ce qu'il ne faut pas committer

- Ses lignes `SPIDER_ID`, `CALIBRATION` et `VERIFY` décommentées.
- `spider_SEALK/secrets.h` (identifiants Wi-Fi), déjà ignoré par git.
- Le test avancé dans `trajectory.cpp`.

## 8. Ce qu'il faut envoyer à Rachel

Rachel reporte les valeurs dans `corrections.h` et dans `docs/reproductibilite.md` :

- les deux séries de l'étape 3 et les corrections finales ;
- les mesures de vérification de l'étape 5 ;
- le résultat des tests de base et avancé ;
- toute observation : à-coups, tremblements, patte qui force ou qui traîne.

## Sources

- [@S04, ch. 1, 3 et 4] ; [@S05, ch. 1 p. 8] ; [@S06, corrections.h].
