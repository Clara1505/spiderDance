# Reproductibilité

> **Statut** : squelette v0.5 — à compléter au fil des essais, à valider par l'équipe
> **Dernière mise à jour** : 2026-12-07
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
| Ordinateur (poste de contrôle) | 1 | Système, versions de Python, Docker, Arduino IDE | `[À COMPLÉTER]` |
| Point d'accès Wi-Fi | 1 | Exigence : réseau local sans isolation des appareils [@S03, §9.2]. Réseaux prévus : box personnelle, réseau de l'école, partage de connexion d'un téléphone en secours (déclaré, 2026-11-22) | Absence d'isolation `[À VÉRIFIER]` |
| Caméra | 1 | La caméra permet 60 images par seconde (déclaré, 2026-11-22) | Modèle, réglage et support `[À COMPLÉTER]` (issue #7) |

## 2. Inventaire et calibration par robot

Un tableau par robot, rempli pendant EXP-001 (calibration [@S04, ch. 3 p. 13-14]).

| `SPIDER_ID` | Nom / couleur | Carte | Valeurs min/max des servomoteurs (couvercle de la boîte) | Corrections (R2, R1, L1, L2) | Test de base | Test avancé |
|---|---|---|---|---|---|---|
| 10 | PINK A (boîte KSPR02) | Arduino Nano RP2040 Connect | R2 : H 50-175, F 5-135, T 55-175 ; R1 : H 5-130, F 50-175, T 5-125 ; L1 : H 5-125, F 55-175, T 10-140 ; L2 : H 55-175, F 5-135, T 40-170 | R2 {107.5, 70, 24} ; R1 {104.5, 56.5, 9} ; L1 {98.8, 84.1, 49.8} ; L2 {114.4, 63.7, 39.7} | Réussi (2026-12-07) | Réussi (2026-12-07) |
| 4 | ORANGE A (boîte KSPR12) | Arduino Nano RP2040 Connect | R2 : H 45-165, F 10-125, T 60-170 ; R1 : H 20-130, F 50-170, T 5-120 ; L1 : H 5-115, F 60-175, T 10-135 ; L2 : H 50-170, F 10-130, T 55-170 | `[À COMPLÉTER]` | `[À COMPLÉTER]` | `[À COMPLÉTER]` |
| 15 | FLUO GREEN B (boîte KSPR270) | Arduino Nano RP2040 Connect | R2 : H 55-175, F 0-145, T 55-170 ; R1 : H 5-125, F 40-175, T 5-130 ; L1 : H 5-130, F 50-175, T 10-130 ; L2 : H 50-170, F 5-125, T 35-160 | `[À COMPLÉTER]` | `[À COMPLÉTER]` | `[À COMPLÉTER]` |
| 9 | YELLOW A | Arduino Nano RP2040 Connect (déclaré) | R2 : H 50-175, F 5-125, T 35-155 ; R1 : H 15-105, F 55-175, T 15-125 ; L1 : H 25-110, F 40-155, T 15-135 ; L2 : H 40-170, F 15-120, T 55-155 | `[À COMPLÉTER]` | `[À COMPLÉTER]` | `[À COMPLÉTER]` |

Les `SPIDER_ID` sont lus dans `corrections.h` d'après le nom du robot [@S06, corrections.h l. 19, 26, 32, 236]. Les valeurs
min/max viennent des couvercles des boîtes [@S05, ex. 3 p. 22] ; dernier contrôle inscrit : 29/01/2026 (PINK A),
28/01/2026 (ORANGE A, FLUO GREEN B), 05/06/2026 (YELLOW A). Elles diffèrent de celles de `corrections.h` pour PINK A (11 servomoteurs sur 12)
ORANGE A (L1 F, L2 H min) et YELLOW A (L1 F min), pas pour FLUO GREEN B [@S06, corrections.h l. 138-156, 236-249, 254-272, 349-367]. Décision
d'équipe du 2026-11-22 : les valeurs des couvercles font référence.

**PINK A (EXP-001)** : corrections tirées de la moyenne de deux mesures avec corrections neutres, puis ajustées
pour L1 et L2 d'après la vérification (méthode décrite dans EXP-001, non prévue par [@S04]). Vérification finale
par rapport à (100, 70, 42), tolérance ± 5 mm [@S04, ch. 3 p. 14] :

| Patte | Mesure (x, y, z) | Résultat |
|---|---|---|
| R1 | 100, 73, 41 | Dans la tolérance |
| L1 | 104, 72, 38 | Dans la tolérance |
| L2 | 107, 63, 41 (mesure précédente : 104, 67, 41) | À la limite : écart du même ordre que la précision de mesure |
| R2 | 93, 75, 25 | Hors tolérance : le fémur devrait dépasser sa limite basse (5°) ; écart accepté par les tuteurs (2026-12-06) |

## 3. Logiciel : ce qui est repris, modifié ou écrit par nous

Classement exigé par la décision de reprise du code (ADR-001). Les lignes « à déterminer » se remplissent au
fur et à mesure.

| Élément | Source | Statut | Modification prévue | Référence |
|---|---|---|---|---|
| Firmware du robot (mouvements, calibration, trajectoire) | [@S06] | Repris et **modifié** | Fait : voir les lignes suivantes. Prévu : éventuelle remise à zéro de `traj_length` si l'hypothèse se confirme | ADR-003, EXP-001, EXP-003 |
| `spider_SEALK.ino` | [@S06, spider_SEALK.ino] | Repris et **modifié** | Mode `STANDALONE` pour la calibration ; mapping des broches de [@S05, ch. 1 p. 8] (vérifié servo par servo) ; en calibration, pose envoyée une seule fois au lieu de chaque seconde (stabilise les pattes) | EXP-001 |
| `motors.h` | [@S06, motors.h] | Repris et **modifié** | Un angle n'est envoyé au servomoteur que s'il a changé | EXP-001 |
| `corrections.h` | [@S06, corrections.h] | Repris et **modifié** | Limites des couvercles (PINK A, ORANGE A, YELLOW A) ; corrections de PINK A ; erreur de compilation si aucun `SPIDER_ID` n'est choisi | EXP-001 |
| `trajectory.cpp` | [@S06, trajectory.cpp] | Repris et **modifié** | Séquence du test de base [@S04, ch. 4 p. 15] ; test avancé en local | EXP-001 |
| `outils/test_mapping/test_mapping.ino` | — | **Écrit par nous** | Fait bouger un servomoteur à la fois pour vérifier le câblage, dans les limites du robot choisi | EXP-001 |
| Serveur Wi-Fi / HTTP du robot | [@S06, wifi.cpp, wifi.h] | Repris et **modifié** | Fait : identifiants sortis du code (`secrets.h` local, modèle `secrets_exemple.h`). Prévu : erreur 400 pour une commande inconnue ; port défini à un seul endroit ; réponse après exécution si le premier test échoue | ADR-003 |
| Superviseur multi-robots | [@S07] | Repris | `[À DÉTERMINER]` | ADR-002 |
| Client en ligne de commande | [@S08] | Repris | `[À DÉTERMINER]` | — |
| Envoi parallèle et recalage avant chaque mouvement | — | **Écrit par nous** | — | ADR-002 |
| Lecteur de fichier de chorégraphie, vérifications, mode à blanc | — | **Écrit par nous** | — | ADR-005 |
| Fichier de chorégraphie | — | **Écrit par nous** | — | ADR-005 |
| Protocole de mesure sur vidéo, fiches de relevé | — | **Écrit par nous** | — | ADR-004 |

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
| 1 | Installer l'environnement de programmation | Arduino IDE, carte « Arduino Nano RP2040 Connect » ; câble USB **de données** (un câble de charge seule empêche la détection de la carte, constaté le 2026-11-27) | Carte visible dans Outils → Port | Fait (PINK A) |
| 2 | Calibrer un robot (par `SPIDER_ID`) | `docs/guide-calibration.md`, d'après [@S04, ch. 3 p. 13-14] | Pointes de pattes à ± 5 mm | Fait (PINK A) |
| 3 | Créer le fichier local d'identifiants Wi-Fi (non versionné) | Copier `spider_SEALK/secrets_exemple.h` en `secrets.h` et le remplir | Robot connecté au réseau | |
| 4 | Téléverser le firmware (robot éteint) | `[À COMPLÉTER]` | | |
| 5 | Lancer le poste de contrôle | `[À COMPLÉTER]` | `GET /api/health` répond | |
| 6 | Jouer une chorégraphie en mode à blanc | `[À COMPLÉTER]` | Étapes affichées sans envoi | |
| 7 | Jouer la chorégraphie sur les robots | `[À COMPLÉTER]` | Robots synchronisés à l'œil | |
| 8 | Filmer et relever les écarts | Protocole de l'ADR-004 | Tableau de relevé | |

## 5. Versions

| Composant | Version utilisée | Statut |
|---|---|---|
| Arduino IDE / cœur de carte | Arduino IDE 2.3.11 (capture du 2026-11-27) ; cœur « Arduino Mbed OS Nano Boards » `[À COMPLÉTER : version]` | |
| Bibliothèques (WiFiNINA, ArduinoQueue…) | ArduinoQueue fournie dans `lib/` [@S06] ; Servo `[À VÉRIFIER : fournie par le cœur ou installée]` ; WiFiNINA `[À COMPLÉTER]` | |
| Python | `[À COMPLÉTER]` (S07 : Python 3.11 [@S07, backend/Dockerfile]) | |
| Docker / Docker Compose | `[À COMPLÉTER]` | |
| Navigateur, outil de lecture vidéo image par image | `[À COMPLÉTER]` | |

## 6. Fichiers de configuration locaux (non versionnés)

| Fichier | Contenu | Dans le dépôt |
|---|---|---|
| Identifiants Wi-Fi du firmware | SSID, mot de passe, nom d'hôte, dans `spider_SEALK/secrets.h` (ignoré par git, règle `secrets.*`) | Modèle `secrets_exemple.h` avec valeurs **factices** seulement |
| Adresses et ports des robots | Une adresse par `SPIDER_ID` | Modèle avec valeurs factices seulement |
| Fichier `.env` du superviseur | Réglages du backend | Modèle `.env.example` seulement |

## 7. Résultats de référence

Les mesures (EXP-002, EXP-004) et leurs données sont dans `docs/05-experimentations/` et
`docs/06-validation-resultats.md`. `[À COMPLÉTER]`

## Sources

- [@S03, §1.4, §2.1, §3.2, §9.2] ; [@S04, ch. 1, 3 et 4] ; [@S05, ch. 1 p. 8 et ex. 3 p. 22] ; [@S06] ; [@S07] ;
  [@S08] ; [@S28].
- ADR-001 à ADR-005.