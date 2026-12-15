# EXP-004 — Synchronisation des 3 robots pendant la chorégraphie complète

**Date** : 2026-12-14, 12 h 43 (journal et vidéos du même passage)
**Robot(s) / SPIDER_ID** : PINK A (10, rose), ORANGE A (4, orange), FLUO GREEN B (15, vert)
**Question testée / hypothèses** :
- O1 : chaque ordre est reçu par le robot visé ;
- O2 : l'écart entre robots ne s'accumule pas du début à la fin ;
- O3 : un même mouvement démarre au même instant sur les 3 robots (critère des tuteurs : à l'œil).

## Protocole

### Matériel et logiciel

- 3 robots calibrés (EXP-001), batteries chargées, firmware avec écoute pendant le mouvement (EXP-003),
  déclaré par l'équipe. `[À VÉRIFIER : version exacte téléversée sur chaque robot ; le commit 4c43219 date de
  17 h 27, après ce passage]`
- Ordinateur relié aux robots par le partage de connexion d'un téléphone (EXP-002).
- `mix-musique/choregraphie.py` (horaire absolu, ADR-006), `carte_temps.csv`, `choregraphie.csv` :
  232 temps, environ 118 s ; 57 ordres pour le vert, 55 pour le rose, 52 pour l'orange.
- Envoi anticipé : 60 ms (`--avance-ms`, valeur par défaut).
- Vidéo 1 : téléphone tenu à la main, transmise par WhatsApp (1024 × 576, environ 60 images/s, 120,3 s).
- Vidéo 2 : iPhone 17 Pro **posé, plan fixe**, transmise par WhatsApp (1280 × 720, 30 images/s, 120,5 s),
  les 3 robots visibles en entier.
- Aide à la lecture de la vidéo : `spider_SEALK/outils/mesure_video.py` (écrit par nous ; Python 3,
  OpenCV, NumPy).

### Étapes

1. Robots allumés, posés au sol dans un espace dégagé, batteries chargées.
2. `python choregraphie.py --verifier` : aucun chevauchement signalé.
3. Lancement avec les 3 robots ; la musique et les envois partent de la même origine `t0`.
4. Journal : `journal_choregraphie_124355.csv` (`robot;commande;n;prevu_s;envoi_s;reponse_s;statut`).
5. **Analyse du journal** : pour chaque ordre envoyé à plusieurs robots au même instant prévu, écart entre
   le premier et le dernier envoi, puis entre la première et la dernière réponse.
6. **Lecture de la vidéo 2** (vérification visuelle, en complément des journaux) : la vidéo est regardée
   à l'œil ; l'outil ci-dessous aide à repérer quand chaque robot bouge :
   ```
   python spider_SEALK/outils/mesure_video.py video.mp4 journal_choregraphie_124355.csv \
       --robot orange=520,545,230 --robot rose=850,420,150 --robot vert=1030,345,95
   ```
   (`nom=x,y,demi-largeur` : position de chaque robot sur la première image, en pixels).
   - Pour chaque image et chaque robot : masque de la couleur du robot (orange, rose ou vert), suivi de sa
     position, puis nombre de pixels du robot qui changent d'une image à la suivante. On obtient un
     « profil de mouvement » par robot.
   - Calage vidéo / journal : on cherche le décalage qui fait le mieux coïncider ces profils avec les
     périodes où chaque robot est censé bouger (instant de réponse + durée du mouvement).
   - Pour chaque ordre envoyé aux 3 robots : décalage de chaque robot par rapport à l'orange, en cherchant
     le retard qui fait le mieux coïncider leurs profils (corrélation), à ±0,5 s, affiné entre deux images.
     On ne garde que les mouvements où la corrélation est d'au moins 0,6.

**Pourquoi l'écart des réponses mesure l'écart de réception** : avec notre firmware, le robot met l'ordre
en file et répond tout de suite (EXP-003). La vidéo mesure, elle, le mouvement des pattes.

## Résultats bruts

### Journal

Données : `donnees/journal_choregraphie_124355.csv`.

| Mesure | Valeur |
|---|---|
| Ordres envoyés / réponses 200 | 164 / 164 (vert 57, rose 55, orange 52) |
| Instant d'envoi − instant prévu | −60 à +2 ms (médiane −59 ms : envoi anticipé de 60 ms) |
| Aller-retour d'un ordre | médiane 115 ms, 95e centile 399 ms, maximum 421 ms |
| Ordres envoyés à plusieurs robots au même instant | 45 (43 aux 3 robots, 2 à 2 robots) |
| Écart d'envoi entre robots (43 ordres à 3 robots) | médiane 1 ms, maximum 2 ms |
| Écart de réponse entre robots (43 ordres à 3 robots) | médiane 19 ms ; 38 ordres sur 43 sous 30 ms ; maximum 143 ms |
| Écart de réponse, ordres avant t = 60 s (19) | médiane 15 ms, maximum 34 ms |
| Écart de réponse, ordres après t = 60 s (24) | médiane 20 ms, maximum 143 ms |

Les plus grands écarts : FORWARD à t = 89,9 s (143 ms : réponse du rose à 90,122 s, des deux autres à
89,979 et 89,981 s), TAP_LEG à t = 68,5 s (54 ms), BACKWARD à t = 51,2 s (34 ms).

### Vidéo 1 (à la main)

Non exploitable : la caméra bouge plus que les pattes et l'image est très compressée. Écarts trouvés de
0 à 500 ms, sans cohérence.

### Vidéo 2 (plan fixe) — vérification visuelle

La vidéo nous a permis de mieux voir si les robots partent ensemble. Les écarts chiffrés de cette fiche
viennent des journaux, plus fiables ; les valeurs ci-dessous, tirées de l'outil d'aide à la lecture, sont
**indicatives** (une image = 33 ms, profils de mouvement approximatifs).

Données : `donnees/mesure_video_124355.csv` (un mouvement par ligne : retard de chaque robot par rapport
à l'orange, écart entre le premier et le dernier, corrélation).

- Calage : instant vidéo = instant du journal + 0,93 s.
- 34 mouvements retenus sur les 43 envoyés aux 3 robots (9 écartés : corrélation sous 0,6, surtout des
  FLEX du vert, petit et loin de la caméra).
- Un mouvement retenu est écarté à la main : TAP_LEG à t = 82,2 s (401 ms). La patte qui tape du rose est
  peu visible depuis la caméra (profil faible et bruité), et le journal montre une réception à l'heure
  (écart de 21 ms). C'est un artefact de mesure `[HYPOTHÈSE]`.

| Mesure (33 mouvements) | Valeur |
|---|---|
| Écart entre le premier et le dernier robot | médiane 40 ms ; 25 sur 33 sous 67 ms (2 images) ; 32 sur 33 sous 100 ms ; maximum 105 ms |
| Mouvements sur place (FLEX, TAP_LEG, APPLAUD, RAVE, SPUTNIK) : 23 | médiane 37 ms |
| Mouvements de marche (FORWARD, BACKWARD, CRAB) : 10 | médiane 74 ms |
| Avant t = 60 s (14) / après (19) | médiane 39 ms / 44 ms ; maximum 85 ms / 105 ms |
| Retard médian par rapport à l'orange | rose 14 ms, vert 30 ms |

Le plus grand écart (105 ms) est le FORWARD à t = 89,9 s : le rose part environ 105 ms après l'orange, le
vert 6 ms après. C'est l'ordre que le rose a reçu 141 ms en retard dans le journal.

Observation à l'œil (Eva) : aucun retard observé.

## Analyse

- **O1** — [FAIT] 164 ordres sur 164 reçus (réponse 200).
- **O2** — [FAIT] L'écart de réception ne grossit pas (15 puis 20 ms en médiane, journaux) ; la vidéo
  montre la même stabilité. Le retard du rose à 89,9 s ne se retrouve pas sur les ordres suivants : c'est
  ce qu'assure l'horaire absolu (ADR-006).
- **O3** — [FAIT] Les ordres sont reçus à 19 ms près en médiane (journaux). Sur la vidéo, les robots
  partent ensemble et aucun retard n'a été vu à l'œil, critère retenu avec les tuteurs (ADR-002). L'outil
  d'aide à la lecture donne un ordre de grandeur cohérent : quelques centièmes de seconde (indicatif).
- **Le journal et la vidéo se recoupent** : le seul ordre reçu nettement en retard (rose, 89,9 s) est aussi
  le mouvement le plus décalé sur la vidéo. Un retard réseau se traduit directement en retard de départ
  pour ce robot, sur ce mouvement seulement.
- **Valeurs vidéo à prendre avec prudence** : l'outil d'aide à la lecture donne des écarts un peu plus grands
  que les journaux (40 ms en médiane contre 19 ms), et plus grands sur la marche que sur les mouvements sur
  place. `[HYPOTHÈSE]` Résolution de 33 ms par image, taille et orientation différentes des robots à
  l'image, début de pas peu visible. C'est pourquoi les chiffres retenus sont ceux des journaux.
- Limites : un seul passage ; les journaux mesurent la réception de l'ordre, pas le départ des pattes ;
  la vidéo (30 images/s) ne donne qu'une vérification visuelle.
- La vidéo sert à **vérifier à l'œil**, pas à donner les chiffres de référence : ceux-ci viennent des
  journaux. Aucun traitement d'image dans le système lui-même (ADR-004).

## Conclusion

O1 validé (réception) ; O2 validé (écart de réception stable, confirmé à l'image) ; O3 validé au critère
des tuteurs (à l'œil), avec un écart de réception de 19 ms en médiane, sur un passage.

## Suite

- Rejouer 2 ou 3 passages, filmés en plan fixe à 60 images/s avec le fichier d'origine (pas WhatsApp),
  pour confirmer les chiffres et réduire l'incertitude.
- Contrôler l'outil à la main sur 5 mouvements (lecture image par image, méthode de l'ADR-004).

## Sources

- ADR-002 (critère des tuteurs), ADR-004 (méthode de mesure), ADR-006 (horaire absolu).
- EXP-002 (latence), EXP-003 (firmware).
- `mix-musique/choregraphie.py` ; `spider_SEALK/outils/mesure_video.py`.
- Données : `donnees/journal_choregraphie_124355.csv`, `donnees/mesure_video_124355.csv`.
- Vidéos `WhatsApp_Video_2026-12-14_at_15.37.51.mp4` (à la main) et `…15.37.37.mp4` (plan fixe), hors
  dépôt (les vidéos ne sont pas versionnées).
