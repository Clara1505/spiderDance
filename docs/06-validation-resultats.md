# 06 — Validation et résultats

> **Statut** : v1.0 — synthèse des fiches EXP-001 à EXP-005, à valider par l'équipe
> **Dernière mise à jour** : 2026-12-14
> **Légende** : `[FAIT]` vérifié et sourcé · `[HYPOTHÈSE]` raisonnement non vérifié · `[À VÉRIFIER]` plausible mais non confirmé
> **Citations** : `[@ID, localisation]`, clés définies dans `docs/sources.bib`

Ce document reprend, objectif par objectif (`docs/02`, §3.2), ce qui a été mesuré. Le détail des protocoles
et les données brutes sont dans les fiches de `docs/05-experimentations/`.

## 1. Objectifs : visé contre obtenu

| Objectif | Critère | Obtenu | Verdict | Fiche |
|---|---|---|---|---|
| O1 · Communication | 100 % des ordres exécutés | 164 ordres sur 164 reçus (réponse 200) lors du passage complet du 14/12 ; la danse va jusqu'au bout sur les 3 robots. L'exécution n'est pas vérifiée ordre par ordre (la vidéo mesure 33 mouvements communs sur 43) | Atteint sur 1 passage (réception) | EXP-003, EXP-004 |
| O2 · Départ commun, pas de cumul | Un décalage ne se reporte pas sur la suite | Écart médian de réception stable entre la 1re et la 2e moitié : 15 → 20 ms (journaux). Le seul retard net (rose, 89,9 s) disparaît au mouvement suivant, dans le journal comme sur la vidéo | Atteint | EXP-004 |
| O3 · Synchronisation | Synchronisé à l'œil ; écart mesuré | Ordre reçu à 19 ms près en médiane (journaux) ; sur la vidéo en plan fixe, les robots partent ensemble, aucun retard vu à l'œil | Atteint | EXP-004 |
| O4 · Chorégraphie | Figures enchaînées sans intervention | 118 s, 5 morceaux, 232 temps, 52 à 57 ordres par robot | Atteint | ADR-005, EXP-004 |
| O5 · Comportement collectif | Figure identifiable à plusieurs | Canon, miroir, vague | Atteint (à confirmer par les tuteurs) | `choregraphie.csv` |
| O6 · Reproductibilité | Procédure rejouée par un tiers | Procédure écrite (`reproductibilite.md`, `guide-calibration.md`, README) ; pas encore rejouée par une personne extérieure | Partiel | — |
| Nombre de robots | 3 ou 4 | 3 ; YELLOW A n'est pas calibré | Partiel | EXP-001 |

## 2. Principaux chiffres

| Mesure | Valeur | Fiche |
|---|---|---|
| Latence au repos (aller-retour HTTP) | médiane 112 à 124 ms ; 95e centile ≈ 400 ms ; 0 perte sur 688 requêtes | EXP-002 |
| Latence en dansant | médiane 115 ms ; maximum 421 ms ; 0 perte sur 164 ordres | EXP-004 |
| Écart d'envoi entre robots | médiane 1 ms, maximum 2 ms | EXP-004 |
| Écart de réception entre robots | médiane 19 ms ; 38 ordres sur 43 sous 30 ms ; maximum 143 ms | EXP-004 |
| Vidéo en plan fixe (iPhone 17 Pro, 30 images/s) | Les robots partent ensemble à l'œil ; le retard du rose à 89,9 s se voit à l'image. Ordre de grandeur donné par l'outil d'aide à la lecture : quelques centièmes de seconde (indicatif, EXP-004) | EXP-004 |
| Durée d'un même mouvement entre robots | 9 ms au plus (firmware du 12/12) ; 5 à 106 ms (firmware v2, mesure) | EXP-005 |
| Calibration | PINK A : 2 pattes dans ± 5 mm, 1 à la limite, R2 hors tolérance (acceptée) ; ORANGE A et FLUO GREEN B : écarts jusqu'à 8 mm | EXP-001 |

## 3. Ce qui a fonctionné, et pourquoi

- **L'horaire absolu calé sur la musique** (ADR-006) : chaque pas part à son instant, quel que soit le
  précédent. C'est ce qui empêche le cumul (O2) et met les pas sur la musique.
- **Un fil d'envoi par robot** : l'envoi aux 3 robots se fait à 1 à 2 ms près.
- **La vérification avant de jouer** (`--verifier`, durées mesurées + marge) : aucun chevauchement de
  mouvements pendant la danse.
- **Des diagnostics en changeant une chose à la fois** : câble, proxy, câblage des servos, à-coups,
  ordres perdus (`docs/05-experimentations/`).

## 4. Ce qui n'a pas fonctionné, ou pas complètement, et pourquoi

- **Rendez-vous « attendre que tous les robots aient fini »** (ADR-002) : impossible avec le firmware
  d'origine, qui répond avant d'exécuter et n'écoute pas pendant un mouvement (EXP-003). Remplacé par l'ADR-006.
- **Ordres perdus le 12/12** (10 à 36 sur 46, robot vert) : d'abord attribués au firmware, ils venaient
  d'un robot qui se fige après un pas de crabe, batterie faible `[HYPOTHÈSE, sans relevé de tension]`.
  Avec une autre batterie, le vert finit la danse (EXP-003).
- **Effet de bord du firmware v2** : les mouvements mesurés sont 9 à 14 % plus courts et plus dispersés,
  probablement parce que le temps de lecture du Wi-Fi est compté comme du temps de mouvement
  `[HYPOTHÈSE]`. Correction identifiée, non testée (EXP-005).
- **Calibration** : tolérance de ± 5 mm pas atteinte sur toutes les pattes ; la précision de la mesure à
  l'équerre (3 à 4 mm, voire 8 mm) est du même ordre que la tolérance (EXP-001).
- **À-coups des hanches** : la cause est dans le firmware, pas dans le matériel, mais n'est pas trouvée
  (EXP-001).
- **Première vidéo** (tenue à la main) : inexploitable ; refaite en plan fixe (EXP-004).

## 5. Limites des résultats

- Un seul passage complet mesuré (14/12, 12 h 43). Les chiffres sont à confirmer sur 2 ou 3 passages.
- La vidéo (30 images/s) sert à vérifier à l'œil ; les écarts chiffrés viennent des journaux, qui mesurent la
  réception de l'ordre et non le départ des pattes.
- Version exacte du firmware sur chaque robot lors du passage du 14/12 : déclarée, non tracée
  `[À VÉRIFIER]`.
- Mesures de durée en v2 probablement influencées par le firmware v2 lui-même (EXP-005).

## 6. Points ouverts

- Tension des batteries : jamais relevée. La cause « batterie faible » des ordres perdus du 12/12 reste
  une hypothèse (EXP-003). À relever au multimètre avant et après une danse.
- Passage où le rose n'a pas fini son dernier mouvement (déclaré par l'équipe) : journal et heure non
  retrouvés (EXP-003).
- Calibration de FLUO GREEN B : méthode de mesure et tests au sol non documentés (EXP-001).
- Version du firmware sur chaque robot lors du passage du 14/12 à 12 h 43 (EXP-004).

## Sources

- EXP-001 à EXP-005 ; ADR-002, ADR-005, ADR-006 ; `docs/02-probleme-objectifs.md`.
- Données : `docs/05-experimentations/` (journaux, mesures, lecture de la vidéo).
