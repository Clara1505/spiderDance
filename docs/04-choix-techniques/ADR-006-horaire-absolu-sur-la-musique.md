# ADR-006 — Départ de chaque mouvement à un instant absolu calé sur la musique

**Date** : 2026-12-14 (décision appliquée depuis le 2026-12-12, commit `ef4827d`) 
**Statut** : Accepté. **Remplace** la décision de l'ADR-002 (rendez-vous « attendre que tous les robots
soient disponibles ») et la règle 3 de l'ADR-005. L'architecture centralisée de l'ADR-002 est conservée.
**Citations** : `[@ID, localisation]`, clés définies dans `docs/sources.bib`
**Légende** : `[FAIT]` vérifié et sourcé · `[HYPOTHÈSE]` raisonnement non vérifié · `[À VÉRIFIER]` plausible mais non confirmé

---

## Contexte

L'ADR-002 avait retenu l'option A+ : l'ordinateur envoie le mouvement *n* à tous les robots, **attend
que tous soient disponibles**, puis envoie le mouvement *n+1*. Elle reposait sur une hypothèse :
« un robot est disponible quand il répond à `GET /api/health` » `[HYPOTHÈSE de l'ADR-002]`.

Ce que les essais et la lecture du code ont montré :

- [FAIT] Avec le firmware de l'an dernier, le robot répond à la requête **avant** d'exécuter l'ordre
  [@S06, wifi.cpp l. 115-123]. Sa réponse ne dit donc pas quand le mouvement se termine.
- [FAIT] Pendant un mouvement, ce firmware ne lit pas les requêtes : elles attendent ou échouent
  (EXP-003). On ne peut donc pas savoir depuis l'ordinateur qu'un robot a fini, et l'hypothèse de
  l'ADR-002 est fausse pour ce firmware.
- [FAIT] La chorégraphie est jouée **sur une musique** (mix de 5 morceaux, 232 temps, environ 118 s). Un
  rendez-vous qui attend le robot le plus lent ajoute un temps mort variable après chaque mouvement :
  les pas ne tomberaient plus sur les temps de la musique.
- [FAIT] Les durées de chaque mouvement ont été mesurées sur chaque robot avec la route `/api/timing`
  ajoutée au firmware (EXP-005). Avec le firmware final, les trois robots font le même mouvement à
  9 ms près ; une première série du robot vert était pourtant 6 à 9 % plus rapide (EXP-005).
- Critère des tuteurs (2026-11-17, relayé par l'équipe) : synchronisé à l'œil ; si les robots se
  décalent, ils **se recalent sur le mouvement suivant** (ADR-002).

## Options envisagées

| Option | Principe | Avantages | Inconvénients | Source |
|---|---|---|---|---|
| **A+ (ADR-002)** | Attendre que tous répondent à `/api/health` avant le mouvement suivant | Recalage explicite | Impossible avec le firmware d'origine : il répond avant d'exécuter et n'écoute pas pendant un mouvement ; temps mort variable, incompatible avec la musique | [@S06, wifi.cpp l. 115-123] ; EXP-003 |
| **A+ avec `/api/status`** | Même rendez-vous, mais en lisant le champ `busy` de la route ajoutée à notre firmware | Recalage réel sur la fin de chaque mouvement | Route disponible seulement le 14/12 ; temps mort toujours incompatible avec la musique ; non testé | EXP-003 |
| **Horaire absolu (retenu)** | Chaque ordre a son instant, compté depuis le début de la musique ; l'ordinateur l'envoie à cet instant, quoi qu'il se soit passé avant | Pas de cumul par construction ; calé sur les temps de la musique ; une seule horloge (celle de l'ordinateur) | Il faut connaître la durée de chaque mouvement ; aucun retour : un robot en retard n'est pas attendu | [@S17] ; EXP-005 |
| **B. Danse stockée à bord + « go »** | Chaque robot joue seul sa séquence après un signal | Un seul instant à synchroniser | Les horloges des robots dérivent [@S16, introduction] ; aucune correction pendant 118 s ; plus de travail sur le firmware | [@S27, §IV et §VIII] |

## Décision

**Horaire absolu calé sur la musique**, joué par `mix-musique/choregraphie.py` (écrit par Aïda) :

1. `mix_spiderdance.py` produit `carte_temps.csv` : l'instant de chacun des 232 temps du mix.
2. `choregraphie.csv` donne, ligne par ligne : `temps;robots;commande;n;commentaire`. Les robots sont
   un nom, plusieurs noms séparés par `+`, ou `tous`.
3. Avant de jouer, `--verifier` contrôle que chaque robot a fini son mouvement précédent avant le
   suivant : durée mesurée du mouvement × `n` + pause de 300 ms du firmware + marge de 100 ms.
4. Au lancement, l'ordinateur prend une origine commune `t0` (horloge `time.perf_counter`) au départ
   de la musique. Chaque ordre est envoyé à `t0 + instant du temps − 60 ms` (option `--avance-ms`,
   pour compenser la latence Wi-Fi). Un fil d'envoi par robot : un robot lent à répondre ne retarde
   pas les autres.
5. Chaque envoi est noté dans `journal_choregraphie_<heure>.csv` (instant prévu, envoi, réponse,
   statut).

**Ce qui remplace le recalage** : l'instant de départ d'un mouvement ne dépend jamais de la fin réelle
du mouvement précédent. Un retard sur un pas n'est donc pas reporté sur le suivant, tant que chaque
mouvement finit avant le suivant, ce que `--verifier` garantit avec la marge de 100 ms.

## Justification

1. [FAIT] Le rendez-vous de l'ADR-002 ne pouvait pas fonctionner avec le firmware d'origine (réponse
   avant exécution, aucune lecture pendant un mouvement) [@S06, wifi.cpp l. 115-123] ; EXP-003.
2. [FAIT] Résultats du passage complet du 2026-12-14 (EXP-004), d'après les journaux : 164 ordres reçus
   sur 164 ; envoi aux 3 robots à 1 ms près (maximum 2 ms) ; réponses à 19 ms près en médiane (maximum
   143 ms). L'écart médian **ne grossit pas** : 15 ms en première moitié, 20 ms en seconde. La vidéo en
   plan fixe confirme à l'œil que les robots partent ensemble.
3. [FAIT] Un retard n'est pas reporté : à t = 89,9 s, le rose reçoit son ordre 141 ms après les autres et
   on le voit partir juste après eux sur la vidéo ; aux ordres suivants, il est de nouveau à l'heure (EXP-004).
4. [FAIT] Une seule horloge sert de référence, celle de l'ordinateur : la dérive des horloges des robots
   n'intervient pas [@S16, introduction].
5. [FAIT] Les durées varient d'un robot à l'autre et d'une version du firmware à l'autre (première série
   du vert 6 à 9 % plus rapide ; mouvements 9 à 14 % plus courts mesurés avec le firmware v2, EXP-005). En enchaînant les pas sans repère commun, un tel écart s'ajouterait à chaque
   pas ; avec l'horaire absolu, chaque pas repart à l'heure.
6. Idée reprise de l'état de l'art : une danse = des primitives posées sur les temps de la musique, avec
   vérification de faisabilité avant de jouer [@S17].

## Conséquences / risques

| Risque | Source | Parade |
|---|---|---|
| Durées encore estimées pour STAND, WINGS, SHURIKEN, SKATER, ZOUK ; durées v2 plus courtes et plus dispersées | `choregraphie.py` (`ESTIMEES`) ; EXP-005 | Marge de 100 ms ; durées du fichier plus longues que les durées v2, donc vérification prudente |
| Pointe réseau : un ordre peut arriver jusqu'à environ 400 ms après l'envoi (5 % des requêtes) ; le robot concerné part en retard sur ce pas | EXP-002 | Le retard ne se reporte pas sur les pas suivants ; réseau dédié plutôt que partage de connexion (perspective) |
| Aucun retour : un robot qui n'a pas fini reçoit quand même l'ordre suivant | — | Notre firmware le met en file au lieu de le perdre (EXP-003) ; `--verifier` avant chaque passage. Avec le firmware v2, une requête lue pendant un mouvement fait avancer les pattes d'un coup `[HYPOTHÈSE]`, EXP-005 |
| Batterie faible : le robot se fige ou redémarre en plein mouvement, sans que l'ordinateur le sache (constaté sur le vert les 12 et 13/12) | EXP-003 | Batteries pleines ; robots redémarrés avant la démo ; un robot revenu reprend au mouvement suivant (`choregraphie.py`) |
| Un seul passage mesuré ; les journaux mesurent la réception de l'ordre, pas le départ des pattes | EXP-004 | Rejouer 2 ou 3 passages, filmés en plan fixe |

**Effets sur les autres documents** :

- **ADR-002** : statut passé à « Remplacé en partie par ADR-006 » (architecture centralisée conservée).
- **ADR-005** : mis à jour le 2026-12-14 (format CSV calé sur les temps de la musique ; règle 3 remplacée).
- **ADR-004** : la comparaison prévue « EXP-002 sans recalage / EXP-004 avec recalage » n'a pas été faite
  sur vidéo. La comparaison avant / après porte sur l'ancien et le nouveau firmware (EXP-003, EXP-004).
  Les chiffres viennent des journaux ; la vidéo en plan fixe sert à vérifier à l'œil (ADR-004 mis à jour).
- **Objectifs** (`docs/02`) : O2 reformulé le 2026-12-14 ; le critère (pas de cumul) est inchangé.
- **Perspective** : avec `/api/status`, un mode hybride devient possible : horaire absolu, plus une
  vérification que chaque robot a fini (`busy = false`) avant l'instant suivant.

## Sources

- [@S06, wifi.cpp l. 115-123] Réponse avant exécution.
- [@S16, introduction] Dérive des horloges.
- [@S17] Chorégraphie de drones : primitives calées sur la musique, vérification de faisabilité.
- [@S27, §IV et §VIII] Trajectoire stockée à bord et départ diffusé (option écartée).
- `mix-musique/choregraphie.py`, `carte_temps.csv`, `choregraphie.csv` (dépôt, commits `ef4827d` et `a341883`).
- EXP-002 (liaison Wi-Fi), EXP-003 (hypothèses sur le firmware), EXP-004 (synchronisation), EXP-005 (durées).
- ADR-002, ADR-004, ADR-005.
