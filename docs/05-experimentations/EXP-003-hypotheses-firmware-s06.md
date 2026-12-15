# EXP-003 — Ordres perdus : hypothèses sur le firmware de l'an dernier, et vraie cause

**Date** : du 2026-12-07 au 2026-12-14 ; mise à jour le 2026-12-14 avec les réponses d'Aïda
**Robot(s) / SPIDER_ID** : PINK A (10, rose), ORANGE A (4, orange), FLUO GREEN B (15, vert)
**Question testée / hypothèses** : les points repérés à la lecture du firmware S06 (CLAUDE.md §4.7.1)
sont-ils réels, et gênent-ils une chorégraphie à plusieurs robots ?

| ID | Hypothèse | Source |
|---|---|---|
| H1 | Pendant un mouvement, le robot ne lit pas les requêtes : un ordre envoyé à ce moment attend ou échoue | [@S03, §6.4] ; [@S06, body.h l. 55-134] |
| H2 | `traj_length` n'est jamais remis à zéro : au-delà de 60 commandes cumulées, les nouvelles sont ignorées | [@S06, trajectory.h l. 45-47, 81-83] |
| H3 | En mode WIFI, la séquence de `trajectory.cpp` est jouée au démarrage | [@S06, spider_SEALK.ino l. 79] |
| H4 | `DSLEEP` n'a aucun cas dans `Body::process` : il ne fait rien d'autre que la pause de 300 ms | [@S06, body.h l. 59-129] |
| H5 | (ADR-002) « disponible » = répond à `/api/health` | ADR-002 |

## Protocole

### Matériel et logiciel

- 3 robots calibrés (EXP-001), Arduino Nano RP2040 Connect, mode WIFI, partage de connexion.
- Chorégraphie musicale `mix-musique/choregraphie.py` : 46 ordres par robot (138 au total), environ
  116 s ; puis la version plus dense : 52 à 57 ordres par robot (164 au total).
- Firmware « avant » : S06 avec les modifications d'Aïda du 2026-12-12 (commit `12da284`) : route
  `/api/timing`, reconnexion Wi-Fi automatique, vidage de la trajectoire avant chaque commande.
  D'après git, c'est la version du 12/12 au soir (aucun commit de firmware entre `12da284` et `4c43219`).
  Non confirmé sur les robots.
- Firmware « après » : le même, plus la modification de Rachel (commit `4c43219`, 2026-12-14) :
  - `legcontroller.h` : `runIdleHook()` appelée toutes les 20 ms pendant que les pattes bougent ;
    `idleDelay(300)` remplace la pause de 300 ms ;
  - `wifi.cpp` : `Wifi::poll` lit la ligne de requête avec un budget de 100 ms ; la trajectoire n'est
    vidée que si aucun ordre n'attend ; réponse 503 `queue_full` si la file est pleine ; nouvelle route
    `GET /api/status` → `{busy, pending, seq}` ;
  - `spider_SEALK.ino` : `Wifi::enableBackgroundPolling(trajectory)` dans `setup()` (mode WIFI).

### Étapes

1. Lecture du code pour H2, H3, H4.
2. Trois passages complets de la chorégraphie à 138 ordres avec le firmware « avant »
   (12/12/2026, 18 h 54, 19 h 13, 19 h 36), journal de chaque envoi.
3. Téléversement du firmware « après » sur les 3 robots (robots éteints pendant le téléversement).
4. Passage complet de la chorégraphie dense à 164 ordres (14/12/2026, 12 h 43), journal.

## Résultats bruts

Fichiers : `mix-musique/journal_choregraphie_185454.csv`, `…_191313.csv`, `…_193605.csv`,
`donnees/journal_choregraphie_124355.csv`.

| Passage | Firmware | Ordres | Échecs (statut ≠ 200) | Premier échec |
|---|---|---|---|---|
| 12/12 18 h 54 | avant | 138 (46 par robot) | vert 36 | vert, CRAB_RIGHT, t = 37,1 s |
| 12/12 19 h 13 | avant | 138 | vert 23, rose 1 | vert, CRAB_RIGHT, t = 37,1 s |
| 12/12 19 h 36 | avant | 138 | vert 10 | vert, CRAB_RIGHT, t = 37,1 s |
| 14/12 12 h 43 | après | 164 (vert 57, rose 55, orange 52) | **0** | — |

Tous les échecs sont des `ConnectTimeout` côté ordinateur (délais : 0,5 s pour la connexion, 3 s pour
la réponse, `choregraphie.py` l. 252).

Détail du passage de 19 h 36 : les 3 ordres CRAB_RIGHT du vert qui suivent un CRAB_LEFT (t = 37,1 s ;
55,9 s ; 74,9 s) échouent tous. Rose et orange font les mêmes pas de crabe sans échec. Après le
changement de firmware, les 6 ordres CRAB_LEFT / CRAB_RIGHT du vert passent.

Observations d'Aïda sur le robot vert (réponses du 2026-12-14) :

- Tests du 13/12 : le vert se **fige en plein mouvement juste après le CRAB_LEFT**, LED allumée, et ne
  repart pas. Cela arrive aussi quand il danse seul (`--ignorer-absents`). Le CRAB_RIGHT à 37,1 s échoue
  parce que le robot est déjà bloqué.
- Même robot, avec la **batterie de l'orange** : danse complète sans erreur
  (`journal_choregraphie_160127.csv`). `[À COMPLÉTER : date de ce passage, firmware utilisé ; journal à
  ajouter au dépôt]`
- 12/12 après-midi, pendant `mesure_mouvements.py` (firmware du 12/12) : le vert décroche deux fois, après
  environ 60 à 70 mouvements depuis l'allumage (estimation) : une fois juste avant WINGS, une fois pendant
  SPUTNIK. Le port USB apparaît et disparaît (carte qui redémarre ?). Seule trace : les trous dans les
  heures de `mesures_spider15.csv` (par exemple 13 h 18 → 13 h 19 avant SPUTNIK). Ce sont les « plantages
  vers 80-100 mouvements » cités dans `choregraphie.py`.
- 14/12, 18 h, firmware v2 : le vert fait toute sa série de mesures sans interruption ; l'orange s'arrête
  plusieurs fois (autour de WINGS et SPUTNIK ; 3e série arrêtée pendant SPUTNIK à 18 h 58).

Le journal de 19 h 36 est cohérent avec un robot qui se bloque ou redémarre : après le CRAB_LEFT de
33,2 s, le vert ne répond plus pendant environ 4 s ; après celui de 53,6 s, pendant plus de 20 s (9 ordres
perdus), puis il répond de nouveau. Cette durée correspond à un redémarrage suivi d'une reconnexion Wi-Fi, qui
réessaie toutes les 5 s [@S06, wifi.cpp l. 23-27] `[HYPOTHÈSE]`.

Passage où « le rose n'a pas fini son dernier mouvement » (déclaré par l'équipe) : journal et heure non
retrouvés.

Lecture du code actuel (commit `4c43219`) :

- H2 : `Trajectory::clear()` remet `cur_index` et `traj_length` à zéro (ajout d'Aïda, commit `12da284`).
- H3 : `Trajectory::setup()` est vide depuis le 2026-12-07 (commit `9161cf6`) ; seul `stand(0)` est
  ajouté au démarrage.
- H4 : toujours aucun cas `DSLEEP` dans `Body::process` ; la commande n'est pas utilisée par la
  chorégraphie.

## Analyse

- **H1** — [FAIT] Confirmée à la lecture : la boucle d'attente des pattes et la pause de 300 ms ne
  laissent pas le serveur lire les requêtes [@S06, body.h l. 55-134]. Corrigée par le firmware v2.
  **Mais H1 n'explique pas les pertes du 12/12.** Avec l'horaire absolu, `--verifier` garantit qu'un
  ordre arrive quand le robot a fini le précédent (marge de 100 ms) : H1 ne joue presque jamais. Les
  pertes viennent du robot vert qui se fige ou redémarre après un CRAB_LEFT, et seulement lui.
- **Cause retenue des pertes : batterie faible du robot vert** `[HYPOTHÈSE]`. Arguments : seul le vert
  échoue ; toujours après un pas de crabe ; même seul ; plus d'erreur avec une autre batterie ; le
  journal montre un robot muet puis de retour (redémarrage probable). Mécanisme supposé : chute de tension
  pendant un mouvement exigeant, qui bloque ou redémarre le RP2040 (non mesuré : pas de relevé de tension).
  Même famille probable pour les décrochages du 12/12 pendant les mesures, et pour l'orange le 14/12 à
  18 h.
- **Ce qui a réellement amené le 0 ordre perdu sur 164 du 14/12** : batteries chargées (déclaré pour la
  démo) et, en appoint, le firmware v2 qui ne perd plus un ordre arrivé pendant un mouvement. La part de
  chacun n'est pas mesurée.
- **H2** — [FAIT] Confirmée par la lecture et corrigée par Aïda (`clear()`). Les « plantages vers
  80-100 mouvements » ne sont pas liés à cette limite : ils surviennent vers 60 à 70 mouvements depuis
  l'allumage, avec une carte qui semble redémarrer (batterie, voir ci-dessus) `[HYPOTHÈSE]`.
- **H3** — [FAIT] Neutralisée : `setup()` vide. Non testée avec la séquence d'origine.
- **H4** — Confirmée à la lecture seulement, non testée sur robot. Sans effet sur notre démo.
- **H5** — [FAIT] Fausse avec le firmware d'origine : le robot répond avant d'exécuter
  [@S06, wifi.cpp l. 115-123] et ne lit rien pendant un mouvement (H1). D'où l'ADR-006. La route
  `/api/status` ajoutée rend ce test possible ; non testée.

## Conclusion

H1 validée et corrigée, mais ce n'était pas la cause des pertes ; H2 validée et corrigée ; H3 neutralisée ;
H4 validée à la lecture seulement ; H5 invalidée, ce qui a conduit à l'ADR-006. Les pertes du 12/12
viennent d'un robot vert qui se fige après un pas de crabe ; cause retenue : batterie faible (hypothèse,
sans relevé de tension). Le 14/12, avec des batteries chargées et le firmware v2 : 0 ordre perdu sur 164.

## Suite

- Relever la tension des batteries avant et après une danse (multimètre), et noter quelle batterie
  équipe quel robot.
- Rejouer 2 ou 3 passages complets avec le nouveau firmware pour confirmer le 0 % de perte.
- Ajouter `journal_choregraphie_160127.csv` au dépôt.
- Tester `/api/status` (champ `busy`) pendant un mouvement long (RAVE).
- Compléter les éléments `[À COMPLÉTER]` et `[À VÉRIFIER]` ci-dessus.

## Sources

- [@S03, §6.4] Robot occupé, requêtes non traitées.
- [@S06, body.h l. 55-134 ; trajectory.h l. 45-47, 81-83 ; spider_SEALK.ino l. 79 ; wifi.cpp l. 115-123].
- [@S06, wifi.cpp l. 23-27] Nouvel essai de connexion toutes les 5 s.
- Dépôt : commits `9161cf6`, `12da284`, `4c43219` ; `mix-musique/choregraphie.py`.
- Réponses d'Aïda (2026-12-14) ; `mesures_spider15.csv`, `mesures_spider4_firmwarev2.csv`.
- Journaux listés dans « Résultats bruts ».
