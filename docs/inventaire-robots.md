# Inventaire des robots et du matériel

> **Statut** : rempli pour les robots n° 1 à 3 ; robot n° 4 (Aïda) partiellement rempli (nom, `SPIDER_ID`, limites) ; détails de la caméra à compléter. À reporter ensuite dans `docs/reproductibilite.md` (issue M1a)
> **Date de l'inventaire** : 2026-11-22 (couvercle du robot n° 4 relevé le 2026-11-27)
> **Rempli par** : Rachel (robots n° 1 à 3)
> **Légende** : `[À COMPLÉTER]` information à relever · `[À VÉRIFIER]` plausible mais non confirmé
> **Citations** : `[@ID, localisation]`, clés définies dans `docs/sources.bib`

Objectif : lever les zones d'ombre 1 et 10 de `docs/gestion-projet.md` : nombre de robots, version
électronique de chacun, `SPIDER_ID`, valeurs min/max des servomoteurs, état, caméra, et **où se trouve
chaque robot** (les robots sont à domicile).

## Avant de commencer

- **Ne rien programmer pendant l'inventaire.** On regarde, on note, on photographie.
- Ne jamais programmer une araignée allumée [@S04, ch. 1 p. 7 ; @S05, ch. 1 p. 8]. Si on allume un robot
  pour vérifier son état, le poser sur les plots, pattes en l'air [@S05, ch. 1 p. 8].
- Les photos servent à l'équipe : ne pas les mettre dans le dépôt public sans vérifier qu'elles ne
  montrent ni identifiant Wi-Fi ni information personnelle.
- Ne jamais écrire dans cette feuille un identifiant ou un mot de passe Wi-Fi (dépôt public).

## A. Matériel commun

| Élément | Relevé |
|---|---|
| Nombre total de robots trouvés | 4 (un par membre de l'équipe) |
| Robots utilisables (visés : 3 ou 4) | 4 robots équipés d'une Arduino Nano RP2040 Connect (déclaré) ; robots n° 1 à 3 en bon état, qui s'allument, servos et USB OK (déclaré) ; robot n° 4 : électronique et état `[À COMPLÉTER]` |
| Mire de calibration | Présente chez chaque membre (déclaré) |
| Règle | Pas de règle commune : chaque membre utilise la sienne |
| Plots (ou cube) pour surélever un robot | Présents chez chaque membre (déclaré) |
| Câbles USB (type de connecteur) | USB B, un par robot, se branche directement sur la RP2040 Connect (déclaré) ; connecteur exact `[À VÉRIFIER]` |
| Piles / batteries et chargeur | 2 piles Li-Ion rechargeables 3,7 V par robot, plus des piles de rechange [@S04, ch. 1 p. 7] ; piles chargées ; chargeur secteur branché sur une prise (déclaré) |
| Caméra (modèle) | `[À COMPLÉTER]` relevé par Aida dans l'issue #7 (M3, EXP-002) |
| Cadence de la caméra (images par seconde) | La caméra permet 60 images par seconde (déclaré) ; réglage à confirmer par Aida dans l'issue #7 (M3, EXP-002) |
| Trépied ou support de caméra | `[À COMPLÉTER]` relevé par Aida dans l'issue #7 (M3, EXP-002) |
| Point d'accès Wi-Fi disponible pour l'équipe | Box personnelle et réseau de l'école ; partage de connexion d'un téléphone en secours. Le réseau de l'école peut isoler les clients entre eux [@S03, §9.2] |

## B. Un bloc par robot

Dupliquer le bloc pour chaque robot. Un robot = une fiche, identifiée par ce qui est écrit dessus (boîte ou
robot), pas seulement par un numéro choisi par nous.

### Robot n° 1

| Question | Relevé |
|---|---|
| Où se trouve-t-il (chez qui) ? | Rachel |
| Nom / couleur / inscription sur le robot ou la boîte | PINK A (robot) ; boîte KSPR02 |
| `SPIDER_ID` (voir `corrections.h` du firmware ; nom par couleur) | 10 [@S06, corrections.h l. 26 et 254-272] |
| Carte de contrôle (nom écrit sur le circuit) | Arduino Nano (SunFounder Nano V4.0) d'origine ; Arduino Nano RP2040 Connect installée |
| Module Wi-Fi visible sur la carte ? | Nano : non. RP2040 Connect : Wi-Fi intégré [@S03, §6.2] |
| Électronique d'alimentation | Carte mère d'origine, « Servo Control Board Wireless Version for Arduino Nano and NRF24L01 » (déclaré) [@S03, §2.1] |
| Compute Module (Raspberry Pi) ajouté ? | Non |
| Alimentation | 2 piles Li-Ion rechargeables 3,7 V [@S04, ch. 1 p. 7] ; chargées (déclaré) |
| S'allume ? (robot **posé sur les plots**) | Oui (déclaré) |
| Les 12 servomoteurs réagissent-ils ? Bruit ou jeu anormal ? | Ils réagissent (déclaré) ; aucun bruit ou jeu anormal signalé |
| Pattes, vis et fixations en bon état ? | Oui (déclaré) |
| Reconnu par l'ordinateur en USB (robot éteint, câble branché) ? | Oui (déclaré) |
| Photos prises (carte, dessous, boîte, couvercle) | Couvercle : oui. Carte, dessous, boîte : `[À COMPLÉTER]` |
| Remarques | Limites du couvercle différentes de `corrections.h` sur 11 servos sur 12 : référence retenue = couvercle (décision d'équipe). `SPIDER_ID` actif dans le `corrections.h` fourni : 16 (CYAN D), à remplacer par 10 avant téléversement [@S06, corrections.h l. 33] |

**Valeurs min/max des servomoteurs**, recopiées depuis le couvercle de la boîte [@S05, ex. 3 p. 22].
Dernier contrôle inscrit : 29/01/2026. Ordre des servomoteurs de chaque patte : hanche (H), fémur (F), tibia (T)
[@S04, ch. 1 p. 7]. Pattes : R2 avant droite, R1 arrière droite, L1 avant gauche, L2 arrière gauche [@S05, ch. 1 p. 8].

| Patte | H min | H max | F min | F max | T min | T max |
|---|---|---|---|---|---|---|
| R2 (avant droite) | 50 | 175 | 5 | 135 | 55 | 175 |
| R1 (arrière droite) | 5 | 130 | 50 | 175 | 5 | 125 |
| L1 (avant gauche) | 5 | 125 | 55 | 175 | 10 | 140 |
| L2 (arrière gauche) | 55 | 175 | 5 | 135 | 40 | 170 |

### Robot n° 2

| Question | Relevé |
|---|---|
| Où se trouve-t-il (chez qui) ? | Eva |
| Nom / couleur / inscription sur le robot ou la boîte | ORANGE A (robot) ; boîte KSPR12 |
| `SPIDER_ID` (voir `corrections.h` du firmware ; nom par couleur) | 4 [@S06, corrections.h l. 19 et 138-156] |
| Carte de contrôle (nom écrit sur le circuit) | Arduino Nano (SunFounder Nano V4.0) d'origine ; Arduino Nano RP2040 Connect installée |
| Module Wi-Fi visible sur la carte ? | Nano : non. RP2040 Connect : Wi-Fi intégré [@S03, §6.2] |
| Électronique d'alimentation | Carte mère d'origine, « Servo Control Board Wireless Version for Arduino Nano and NRF24L01 » (déclaré) [@S03, §2.1] |
| Compute Module (Raspberry Pi) ajouté ? | Non |
| Alimentation | 2 piles Li-Ion rechargeables 3,7 V [@S04, ch. 1 p. 7] ; chargées (déclaré) |
| S'allume ? (robot **posé sur les plots**) | Oui (déclaré) |
| Les 12 servomoteurs réagissent-ils ? Bruit ou jeu anormal ? | Ils réagissent (déclaré) ; aucun bruit ou jeu anormal signalé |
| Pattes, vis et fixations en bon état ? | Oui (déclaré) |
| Reconnu par l'ordinateur en USB (robot éteint, câble branché) ? | Oui (déclaré) |
| Photos prises (carte, dessous, boîte, couvercle) | Couvercle : oui. Carte, dessous, boîte : `[À COMPLÉTER]` |
| Remarques | Limites du couvercle différentes de `corrections.h` pour L1 F (couvercle 60-175, code 55-170) et L2 H min (couvercle 50, code 45) : référence retenue = couvercle (décision d'équipe). `SPIDER_ID` actif dans le `corrections.h` fourni : 16, à remplacer par 4 avant téléversement [@S06, corrections.h l. 33] |

**Valeurs min/max des servomoteurs**, recopiées depuis le couvercle de la boîte [@S05, ex. 3 p. 22].
Dernier contrôle inscrit : 28/01/2026.

| Patte | H min | H max | F min | F max | T min | T max |
|---|---|---|---|---|---|---|
| R2 (avant droite) | 45 | 165 | 10 | 125 | 60 | 170 |
| R1 (arrière droite) | 20 | 130 | 50 | 170 | 5 | 120 |
| L1 (avant gauche) | 5 | 115 | 60 | 175 | 10 | 135 |
| L2 (arrière gauche) | 50 | 170 | 10 | 130 | 55 | 170 |

### Robot n° 3

| Question | Relevé |
|---|---|
| Où se trouve-t-il (chez qui) ? | Clara |
| Nom / couleur / inscription sur le robot ou la boîte | FLUO GREEN B (robot) ; boîte KSPR270 |
| `SPIDER_ID` (voir `corrections.h` du firmware ; nom par couleur) | 15 [@S06, corrections.h l. 32 et 349-367] |
| Carte de contrôle (nom écrit sur le circuit) | Arduino Nano (SunFounder Nano V4.0) d'origine ; Arduino Nano RP2040 Connect installée |
| Module Wi-Fi visible sur la carte ? | Nano : non. RP2040 Connect : Wi-Fi intégré [@S03, §6.2] |
| Électronique d'alimentation | Carte mère d'origine, « Servo Control Board Wireless Version for Arduino Nano and NRF24L01 » (déclaré) [@S03, §2.1] |
| Compute Module (Raspberry Pi) ajouté ? | Non |
| Alimentation | 2 piles Li-Ion rechargeables 3,7 V [@S04, ch. 1 p. 7] ; chargées (déclaré) |
| S'allume ? (robot **posé sur les plots**) | Oui (déclaré) |
| Les 12 servomoteurs réagissent-ils ? Bruit ou jeu anormal ? | Ils réagissent (déclaré) ; aucun bruit ou jeu anormal signalé |
| Pattes, vis et fixations en bon état ? | Oui (déclaré) |
| Reconnu par l'ordinateur en USB (robot éteint, câble branché) ? | Oui (déclaré) |
| Photos prises (carte, dessous, boîte, couvercle) | Couvercle : oui. Carte, dessous, boîte : `[À COMPLÉTER]` |
| Remarques | Limites du couvercle identiques à `corrections.h` sur les 12 servos. `SPIDER_ID` actif dans le `corrections.h` fourni : 16, à remplacer par 15 avant téléversement [@S06, corrections.h l. 33] |

**Valeurs min/max des servomoteurs**, recopiées depuis le couvercle de la boîte [@S05, ex. 3 p. 22].
Dernier contrôle inscrit : 28/01/2026.

| Patte | H min | H max | F min | F max | T min | T max |
|---|---|---|---|---|---|---|
| R2 (avant droite) | 55 | 175 | 0 | 145 | 55 | 170 |
| R1 (arrière droite) | 5 | 125 | 40 | 175 | 5 | 130 |
| L1 (avant gauche) | 5 | 130 | 50 | 175 | 10 | 130 |
| L2 (arrière gauche) | 50 | 170 | 5 | 125 | 35 | 160 |

### Robot n° 4

| Question | Relevé |
|---|---|
| Où se trouve-t-il (chez qui) ? | Aïda |
| Nom / couleur / inscription sur le robot ou la boîte | YELLOW A (couvercle) ; boîte `[À COMPLÉTER]` |
| `SPIDER_ID` (voir `corrections.h` du firmware ; nom par couleur) | 9 [@S06, corrections.h l. 236-249] |
| Carte de contrôle (nom écrit sur le circuit) | Arduino Nano RP2040 Connect installée (déclaré) |
| Module Wi-Fi visible sur la carte ? | RP2040 Connect : Wi-Fi intégré [@S03, §6.2] |
| Électronique d'alimentation | `[À COMPLÉTER]` |
| Compute Module (Raspberry Pi) ajouté ? | `[À COMPLÉTER]` |
| Alimentation | `[À COMPLÉTER]` |
| S'allume ? (robot **posé sur les plots**) | `[À COMPLÉTER]` |
| Les 12 servomoteurs réagissent-ils ? Bruit ou jeu anormal ? | `[À COMPLÉTER]` |
| Pattes, vis et fixations en bon état ? | `[À COMPLÉTER]` |
| Reconnu par l'ordinateur en USB (robot éteint, câble branché) ? | `[À COMPLÉTER]` |
| Photos prises (carte, dessous, boîte, couvercle) | Couvercle : oui. Carte, dessous, boîte : `[À COMPLÉTER]` |
| Remarques | Limites du couvercle identiques à `corrections.h` sauf L1 F min (couvercle 40, code 60) : référence retenue = couvercle (décision d'équipe). `SPIDER_ID` actif dans le `corrections.h` fourni : 16, à remplacer par 9 avant téléversement [@S06, corrections.h l. 33]. Le couvercle porte aussi un tableau « Calibration » (x, y, z), non reporté |

**Valeurs min/max des servomoteurs**, recopiées depuis le couvercle de la boîte [@S05, ex. 3 p. 22].
Dernier contrôle inscrit : 05/06/2026.

| Patte | H min | H max | F min | F max | T min | T max |
|---|---|---|---|---|---|---|
| R2 (avant droite) | 50 | 175 | 5 | 125 | 35 | 155 |
| R1 (arrière droite) | 15 | 105 | 55 | 175 | 15 | 125 |
| L1 (avant gauche) | 25 | 110 | 40 | 155 | 15 | 135 |
| L2 (arrière gauche) | 40 | 170 | 15 | 120 | 55 | 155 |

## C. Synthèse (à remplir en dernier)

| Robot | `SPIDER_ID` | Chez qui | Carte | Électronique | État | Utilisable pour la démonstration |
|---|---|---|---|---|---|---|
| n° 1 PINK A | 10 | Rachel | Nano → RP2040 Connect | Carte mère d'origine | Bon état (déclaré) | `[À COMPLÉTER]` après M1 |
| n° 2 ORANGE A | 4 | Eva | Nano → RP2040 Connect | Carte mère d'origine | Bon état (déclaré) | `[À COMPLÉTER]` après M1 |
| n° 3 FLUO GREEN B | 15 | Clara | Nano → RP2040 Connect | Carte mère d'origine | Bon état (déclaré) | `[À COMPLÉTER]` après M1 |
| n° 4 YELLOW A | 9 | Aïda | RP2040 Connect (déclaré) | `[À COMPLÉTER]` | `[À COMPLÉTER]` | `[À COMPLÉTER]` après M1 |

Questions à trancher à la fin :
1. Combien de robots peut-on réunir pour les essais à plusieurs robots, et où ? Les 4, à l'école (déclaré).
2. Chaque robot a-t-il bien la carte **Arduino Nano RP2040 Connect** (seule carte avec le Wi-Fi du
   firmware de l'an dernier [@S06, wifi.h l. 3-6]) ? Oui, les 4 robots (déclaré).
3. La caméra disponible permet-elle 60 images par seconde (précision de la mesure, ADR-004) ?
   Oui, la caméra le permet (déclaré) ; compléments éventuels dans l'issue #7.

## D. Où reporter le résultat

| Information | Destination |
|---|---|
| Nombre de robots, caméra, matériel commun | `docs/reproductibilite.md` §1 |
| Une ligne par robot : `SPIDER_ID`, nom, carte, min/max | `docs/reproductibilite.md` §2 |
| Robots exclus ou à remplacer, risques nouveaux | `docs/gestion-projet.md` §4 (zones 1 et 10) |
| Compte rendu de la séance | `docs/journal/AAAA-MM-JJ.md` |

Une fois la feuille remplie, cocher l'issue M1a (#3) et enchaîner sur la calibration (issue M1, EXP-001).

## Sources

- [@S03, §2.1, §6.2, §9.2] ; [@S04, ch. 1 p. 7] ; [@S05, ch. 1 p. 8 et ex. 3 p. 22] ; [@S06, wifi.h l. 3-6 ; corrections.h l. 19, 26, 32, 33, 138-156, 236-249, 254-272, 349-367].