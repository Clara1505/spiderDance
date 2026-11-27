# Reproductibilité

> **Statut** : squelette v0.4 — à compléter au fil des essais, à valider par l'équipe
> **Dernière mise à jour** : 2026-11-27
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
| 10 | PINK A (boîte KSPR02) | Arduino Nano RP2040 Connect | R2 : H 50-175, F 5-135, T 55-175 ; R1 : H 5-130, F 50-175, T 5-125 ; L1 : H 5-125, F 55-175, T 10-140 ; L2 : H 55-175, F 5-135, T 40-170 | `[À COMPLÉTER]` | `[À COMPLÉTER]` | `[À COMPLÉTER]` |
| 4 | ORANGE A (boîte KSPR12) | Arduino Nano RP2040 Connect | R2 : H 45-165, F 10-125, T 60-170 ; R1 : H 20-130, F 50-170, T 5-120 ; L1 : H 5-115, F 60-175, T 10-135 ; L2 : H 50-170, F 10-130, T 55-170 | `[À COMPLÉTER]` | `[À COMPLÉTER]` | `[À COMPLÉTER]` |
| 15 | FLUO GREEN B (boîte KSPR270) | Arduino Nano RP2040 Connect | R2 : H 55-175, F 0-145, T 55-170 ; R1 : H 5-125, F 40-175, T 5-130 ; L1 : H 5-130, F 50-175, T 10-130 ; L2 : H 50-170, F 5-125, T 35-160 | `[À COMPLÉTER]` | `[À COMPLÉTER]` | `[À COMPLÉTER]` |
| 9 | YELLOW A | Arduino Nano RP2040 Connect (déclaré) | R2 : H 50-175, F 5-125, T 35-155 ; R1 : H 15-105, F 55-175, T 15-125 ; L1 : H 25-110, F 40-155, T 15-135 ; L2 : H 40-170, F 15-120, T 55-155 | `[À COMPLÉTER]` | `[À COMPLÉTER]` | `[À COMPLÉTER]` |

Les `SPIDER_ID` sont lus dans `corrections.h` d'après le nom du robot [@S06, corrections.h l. 19, 26, 32, 236]. Les valeurs
min/max viennent des couvercles des boîtes [@S05, ex. 3 p. 22] ; dernier contrôle inscrit : 29/01/2026 (PINK A),
28/01/2026 (ORANGE A, FLUO GREEN B), 05/06/2026 (YELLOW A). Elles diffèrent de celles de `corrections.h` pour PINK A (11 servomoteurs sur 12)
ORANGE A (L1 F, L2 H min) et YELLOW A (L1 F min), pas pour FLUO GREEN B [@S06, corrections.h l. 138-156, 236-249, 254-272, 349-367]. Décision
d'équipe du 2026-11-22 : les valeurs des couvercles font référence.

## 3. Logiciel : ce qui est repris, modifié ou écrit par nous

Classement exigé par la décision de reprise du code (ADR-001). Les lignes « à déterminer » se remplissent au
fur et à mesure.

| Élément | Source | Statut | Modification prévue | Référence |
|---|---|---|---|---|
| Firmware du robot (mouvements, calibration, trajectoire) | [@S06] | Repris ; modifications `[À DÉTERMINER]` | Éventuelle remise à zéro de `traj_length` si l'hypothèse se confirme | ADR-003, EXP-003 |
| Serveur Wi-Fi / HTTP du robot | [@S06, wifi.cpp, wifi.h] | Repris et **modifié** | Erreur 400 pour une commande inconnue ; port défini à un seul endroit ; identifiants sortis du code ; réponse après exécution si le premier test échoue | ADR-003 |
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
| 1 | Installer l'environnement de programmation | `[À COMPLÉTER]` | | |
| 2 | Calibrer un robot (par `SPIDER_ID`) | Voir [@S04, ch. 3 p. 13-14] | Pointes de pattes à ± 5 mm | |
| 3 | Créer le fichier local d'identifiants Wi-Fi (non versionné) | `[À COMPLÉTER]` | Robot connecté au réseau | |
| 4 | Téléverser le firmware (robot éteint) | `[À COMPLÉTER]` | | |
| 5 | Lancer le poste de contrôle | `[À COMPLÉTER]` | `GET /api/health` répond | |
| 6 | Jouer une chorégraphie en mode à blanc | `[À COMPLÉTER]` | Étapes affichées sans envoi | |
| 7 | Jouer la chorégraphie sur les robots | `[À COMPLÉTER]` | Robots synchronisés à l'œil | |
| 8 | Filmer et relever les écarts | Protocole de l'ADR-004 | Tableau de relevé | |

## 5. Versions

| Composant | Version utilisée | Statut |
|---|---|---|
| Arduino IDE / cœur de carte | `[À COMPLÉTER]` | |
| Bibliothèques (WiFiNINA, ArduinoQueue…) | `[À COMPLÉTER]` | |
| Python | `[À COMPLÉTER]` (S07 : Python 3.11 [@S07, backend/Dockerfile]) | |
| Docker / Docker Compose | `[À COMPLÉTER]` | |
| Navigateur, outil de lecture vidéo image par image | `[À COMPLÉTER]` | |

## 6. Fichiers de configuration locaux (non versionnés)

| Fichier | Contenu | Dans le dépôt |
|---|---|---|
| Identifiants Wi-Fi du firmware | SSID, mot de passe, nom d'hôte | Valeurs **factices** seulement |
| Adresses et ports des robots | Une adresse par `SPIDER_ID` | Modèle avec valeurs factices seulement |
| Fichier `.env` du superviseur | Réglages du backend | Modèle `.env.example` seulement |

## 7. Résultats de référence

Les mesures (EXP-002, EXP-004) et leurs données sont dans `docs/05-experimentations/` et
`docs/06-validation-resultats.md`. `[À COMPLÉTER]`

## Sources

- [@S03, §1.4, §2.1, §3.2, §9.2] ; [@S04, ch. 1, 3 et 4] ; [@S05, ch. 1 p. 8 et ex. 3 p. 22] ; [@S06] ; [@S07] ;
  [@S08] ; [@S28].
- ADR-001 à ADR-005.