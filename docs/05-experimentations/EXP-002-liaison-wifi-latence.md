# EXP-002 — Liaison Wi-Fi ordinateur ↔ robots : latence et pertes au repos

**Date** : 2026-12-14 (deux mesures, à 10 h 59 et 11 h 02)
**Robot(s) / SPIDER_ID** : PINK A (10, « rose »), ORANGE A (4, « orange »), FLUO GREEN B (15, « vert »)
**Question testée / hypothèse** : avec trois robots connectés en même temps, combien de temps met une
requête HTTP pour faire l'aller-retour, et en perd-on ? Le rapport de l'an dernier signale que le
multi-robots n'a pas été testé [@S03, §6.8].

> **Écart avec le plan initial** : l'ADR-004 prévoyait pour EXP-002 une mesure vidéo de référence
> « sans recalage ». Elle n'a pas été faite. Cette fiche mesure la liaison elle-même ; la comparaison
> avant / après porte sur le firmware (EXP-003) et la synchronisation sur les journaux (EXP-004).

## Protocole

### Matériel et logiciel

- 3 robots avec Arduino Nano RP2040 Connect, firmware en mode WIFI, serveur HTTP sur le port 2021
  [@S06, wifi.h l. 14]. `[À VÉRIFIER : firmware présent sur chaque robot à 11 h 02, avant ou après l'écoute
  pendant le mouvement (EXP-003)]`. Au repos, les deux versions traitent les requêtes dans la même boucle.
- Robots au repos (aucun ordre de mouvement pendant la mesure).
- Réseau : partage de connexion d'un téléphone ; ordinateur et robots sur ce réseau. `[À COMPLÉTER : modèle du téléphone]`
- Ordinateur sous Windows, proxy système désactivé pour ces requêtes (`NO_PROXY`, voir journal du
  projet). `[À COMPLÉTER : version de Python et de requests]`
- Outil : `spider_SEALK/outils/latence.py` (écrit par nous).

### Étapes

1. Allumer les 3 robots et attendre leur connexion au Wi-Fi.
2. Lancer :
   `python latence.py --robot rose=<IP> --robot orange=<IP> --robot vert=<IP>`
   (valeurs par défaut : `--duree 60`, `--intervalle 0.25`, `--timeout 1.0`, port 2021).
3. Le script vérifie d'abord que chaque robot répond à `/api/health` (attente maximale `--attente 30` s ;
   `--forcer` pour lancer malgré tout). Cette vérification a été ajoutée **après** la première mesure.
4. Pendant 60 s, un fil par robot envoie `GET /api/health` toutes les 0,25 s (en-tête
   `Connection: close`) et note l'instant, l'aller-retour et le statut.
5. Les résultats sont écrits dans `latence_<heure>.csv` (`robot;t_s;rtt_ms;statut`).

## Résultats bruts

Fichiers : `donnees/latence_105947.csv` et `donnees/latence_110237.csv`.

**Mesure 1 (10 h 59)** — lancée avant que tous les robots soient connectés :

| Robot | Réponses OK | Échecs | Remarque |
|---|---|---|---|
| rose | 233 | 0 | médiane 112 ms, 95e centile 332 ms, maximum 553 ms |
| orange | 150 | 21 | `ConnectTimeout` jusqu'à t ≈ 20 s, puis répond |
| vert | 0 | 60 | `ConnectTimeout` pendant toute la mesure |

**Mesure 2 (11 h 02)** — les 3 robots connectés :

| Robot | Requêtes | Échecs | Médiane | 95e centile | Maximum | Minimum |
|---|---|---|---|---|---|---|
| rose | 230 | 0 | 112 ms | 405 ms | 440 ms | 44 ms |
| orange | 229 | 0 | 124 ms | 404 ms | 441 ms | 39 ms |
| vert | 229 | 0 | 122 ms | 404 ms | 460 ms | 43 ms |

Pointes : 53 requêtes dépassent 300 ms. Elles tombent dans 13 secondes de la mesure, et **dans chacune
de ces 13 secondes, les 3 robots sont touchés**.

## Analyse

- [FAIT] Une fois les robots connectés, aucune perte sur 688 requêtes en 60 s.
- [FAIT] L'aller-retour médian est de 112 à 124 ms ; environ 5 % des requêtes dépassent 400 ms.
- [FAIT] Les pointes sont simultanées sur les 3 robots : elles viennent du réseau ou de l'ordinateur,
  pas d'un robot en particulier. `[HYPOTHÈSE]` partage de connexion du téléphone (non vérifié avec un
  autre point d'accès).
- [FAIT] La mesure 1 montre qu'un robot peut mettre plus de 20 s à rejoindre le réseau, ce qui
  confirme la connexion lente signalée l'an dernier [@S03, §6.8]. D'où la vérification ajoutée au
  script, et la consigne de vérifier les robots avant la démo.
- Ce que la mesure ne dit pas : le robot répond avant de bouger, donc l'aller-retour n'est pas l'écart
  de mouvement entre robots (voir EXP-004).
- Même ordre de grandeur pendant la danse, avec le nouveau firmware sur les 3 robots : médiane 115 ms,
  95e centile 399 ms, maximum 421 ms, aucune erreur sur 164 ordres (EXP-004). Cette mesure en
  conditions réelles complète la mesure au repos.

## Conclusion

Hypothèse « la liaison Wi-Fi tient avec 3 robots » : **validée** au repos (0 perte, médiane ≈ 120 ms),
avec des pointes réseau communes à tous les robots autour de 400 ms.

## Suite

- Refaire la mesure avec un point d'accès dédié pour vérifier l'origine des pointes.
- Avant chaque passage : lancer `latence.py` quelques secondes, ou `choregraphie.py`, qui vérifie aussi
  que les robots répondent.

## Sources

- [@S03, §6.8] Connexion lente, multi-robots non testé.
- [@S06, wifi.h l. 14 ; wifi.cpp l. 98-124] Port et route `/api/health`.
- Données : `donnees/latence_105947.csv`, `donnees/latence_110237.csv`.
