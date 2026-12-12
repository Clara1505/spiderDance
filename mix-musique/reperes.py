#!/usr/bin/env python3
"""
SpiderDance - repérer des moments du mix (phrases chantées) et les caler sur la grille des temps.

Deux méthodes, au choix :

1) AUTOMATIQUE : reconnaissance vocale locale (Whisper) qui CHERCHE les phrases demandées.
   Le script n'affiche que les instants trouvés, pas la transcription.
     python -m pip install faster-whisper
     python reperes.py chercher --phrase "we are the robots" --phrase "thriller night"
   Au premier lancement, le modèle (~460 Mo pour "small") est téléchargé.
   Limite : les voix traitées (vocodeur de Kraftwerk) peuvent être mal reconnues.
   Toujours vérifier à l'oreille, ou utiliser la méthode 2.

2) MANUELLE (la plus fiable) : temps relevés dans Audacity.
   Version simple : mettre en pause au bon moment, lire le temps affiché dans « Sélection »
   (ex. 00h00m12.74s) et l'écrire dans un fichier texte, une ligne par moment :
       robots1 12.74
       robots2 00h00m13.52s
     python reperes.py labels mes_reperes.txt
   Version Audacity 3 (étiquettes) :
   - Ouvrir mix_spiderdance.wav dans Audacity, lancer la lecture.
   - À chaque moment voulu, appuyer sur Ctrl+M (ajoute un repère à la position de lecture),
     puis taper un nom (ex. robots1, robots2, robots3) et Entrée.
   - Fichier > Exporter > Exporter les étiquettes... -> reperes_audacity.txt
     python reperes.py labels reperes_audacity.txt

Dans les deux cas, le script lit carte_temps.csv (produit par mix_spiderdance.py), cale chaque
moment sur le temps le plus proche et écrit reperes.csv :
  nom ; instant_s ; temps ; mesure ; temps_dans_mesure ; section ; decalage_ms
Le numéro de "temps" est celui à utiliser dans la chorégraphie.
"""
import argparse
import bisect
import csv
import difflib
import os
import re
import sys


def charger_carte(chemin):
    if not os.path.exists(chemin):
        sys.exit(f"{chemin} introuvable : lance d'abord mix_spiderdance.py")
    with open(chemin, encoding="utf-8") as f:
        lignes = list(csv.DictReader(f, delimiter=";"))
    return [(float(l["debut_s"]), l) for l in lignes]


def caler(carte, instant):
    """Renvoie le temps de la grille le plus proche de `instant`."""
    instants = [c[0] for c in carte]
    j = bisect.bisect_left(instants, instant)
    candidats = [k for k in (j - 1, j) if 0 <= k < len(carte)]
    k = min(candidats, key=lambda k: abs(instants[k] - instant))
    return carte[k]


def normaliser(mot):
    return re.sub(r"[^\w']", "", mot.lower())


def chercher(audio, phrases, modele, langue):
    try:
        from faster_whisper import WhisperModel
    except ImportError:
        sys.exit("Module manquant : python -m pip install faster-whisper")
    print(f"Chargement du modèle Whisper '{modele}' (premier lancement : téléchargement)...")
    model = WhisperModel(modele, device="cpu", compute_type="int8")
    print("Analyse du mix (peut prendre quelques minutes)...")
    segments, _ = model.transcribe(audio, word_timestamps=True, language=langue)
    mots = []
    for seg in segments:
        for w in seg.words or []:
            m = normaliser(w.word)
            if m:
                mots.append((m, w.start))

    trouves = []
    for phrase in phrases:
        cible = [normaliser(m) for m in phrase.split() if normaliser(m)]
        n = len(cible)
        texte_cible = " ".join(cible)
        dernier = -10.0
        compteur = 0
        for i in range(len(mots) - n + 1):
            fenetre = " ".join(m for m, _ in mots[i:i + n])
            score = difflib.SequenceMatcher(None, fenetre, texte_cible).ratio()
            debut = mots[i][1]
            if score >= 0.75 and debut - dernier > 1.0:   # évite les doublons rapprochés
                compteur += 1
                trouves.append((f"{phrase} #{compteur}", debut, score))
                dernier = debut
        if compteur == 0:
            print(f"  « {phrase} » : non trouvé -> utiliser la méthode manuelle (Audacity)")
    return [(nom, t) for nom, t, _ in sorted(trouves, key=lambda x: x[1])]


def lire_temps(texte):
    """Accepte 12.74 / 12,74 / 00h00m12.74s / 0:12.74 et renvoie des secondes."""
    texte = texte.strip().lower().replace(",", ".")
    m = re.fullmatch(r"(?:(\d+)h)?(?:(\d+)m)?([\d.]+)s?", texte)
    if m:
        h, mi, s = m.groups()
        return int(h or 0) * 3600 + int(mi or 0) * 60 + float(s)
    if ":" in texte:
        mi, s = texte.split(":")[-2:]
        return int(mi) * 60 + float(s)
    raise ValueError(texte)


def lire_labels(chemin):
    """Lit soit un export d'étiquettes Audacity (début<TAB>fin<TAB>texte),
    soit un fichier écrit à la main, une ligne par repère :  nom  temps
    ex.  robots1 12.74   ou   robots1 00h00m12.74s   (les lignes # sont ignorées)."""
    reperes = []
    with open(chemin, encoding="utf-8-sig") as f:
        for num, ligne in enumerate(f, 1):
            ligne = ligne.strip()
            if not ligne or ligne.startswith("#") or ligne.startswith("\\"):
                continue
            try:
                if "\t" in ligne:                       # export Audacity
                    parts = ligne.split("\t")
                    debut = lire_temps(parts[0])
                    nom = parts[2] if len(parts) > 2 and parts[2] else f"repere {len(reperes) + 1}"
                else:                                   # fichier écrit à la main
                    parts = ligne.replace(";", " ").split()
                    debut = lire_temps(parts[-1])
                    nom = " ".join(parts[:-1]) or f"repere {len(reperes) + 1}"
            except (ValueError, IndexError):
                sys.exit(f"Ligne {num} illisible : « {ligne} » (attendu : nom temps, ex. robots1 12.74)")
            reperes.append((nom, debut))
    return reperes


def main():
    p = argparse.ArgumentParser(description="Repères du mix calés sur la grille des temps")
    sub = p.add_subparsers(dest="mode", required=True)
    c = sub.add_parser("chercher", help="recherche automatique de phrases (Whisper)")
    c.add_argument("--phrase", action="append", required=True, help="phrase à chercher (répéter l'option)")
    c.add_argument("--audio", default="mix_spiderdance.wav")
    c.add_argument("--modele", default="small", help="tiny, base, small, medium (plus gros = plus précis, plus lent)")
    c.add_argument("--langue", default=None, help="ex. en, es ; vide = détection automatique")
    lab = sub.add_parser("labels", help="repères posés à la main dans Audacity")
    lab.add_argument("fichier")
    for s in (c, lab):
        s.add_argument("--carte", default="carte_temps.csv")
        s.add_argument("--sortie", default="reperes.csv")
    args = p.parse_args()

    carte = charger_carte(args.carte)
    if args.mode == "chercher":
        reperes = chercher(args.audio, args.phrase, args.modele, args.langue)
    else:
        reperes = lire_labels(args.fichier)

    with open(args.sortie, "w", newline="", encoding="utf-8") as f:
        w = csv.writer(f, delimiter=";")
        w.writerow(["nom", "instant_s", "temps", "mesure", "temps_dans_mesure", "section", "decalage_ms"])
        print(f"\n{'repère':<28}{'instant':>9}{'temps':>7}{'mesure':>8}{'dans mes.':>10}  section")
        for nom, t in reperes:
            t_grille, l = caler(carte, t)
            decalage = round((t - t_grille) * 1000)
            w.writerow([nom, round(t, 3), l["temps"], l["mesure"], l["temps_dans_mesure"], l["section"], decalage])
            print(f"{nom:<28}{t:8.2f}s{l['temps']:>7}{l['mesure']:>8}{l['temps_dans_mesure']:>10}  {l['section']}"
                  f"  ({decalage:+d} ms)")
    print(f"\nÉcrit : {args.sortie}")


if __name__ == "__main__":
    main()
