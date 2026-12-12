#!/usr/bin/env python3
"""
SpiderDance - fabrique le mix musical de la chorégraphie (5 morceaux, tempo d'origine conservé).

Les morceaux ne sont NI accélérés NI ralentis. Chaque extrait dure un nombre entier de mesures
de SON tempo, et commence sur un premier temps : la grille des temps est donc exacte dans chaque
section. Le script produit la carte de tous les temps (instant, mesure, section, tempo) pour
que le lecteur de chorégraphie envoie chaque mouvement pile sur un temps.

Transitions (clé "transition" de la section qui COMMENCE) :
  "rewind" : le morceau précédent repart en arrière en accélérant (disque rembobiné, style DJ)
  "frein"  : le morceau précédent ralentit jusqu'à l'arrêt (platine qu'on coupe)
  "fondu"  : simple fondu de sortie
L'effet REMPLACE la fin du morceau précédent (TEMPS_TRANSITION temps) : il n'ajoute aucune
durée, la grille reste donc exacte.

Prérequis :
  - ffmpeg installé (Windows : winget install Gyan.FFmpeg, puis rouvrir le terminal) ;
  - les fichiers audio des morceaux (achetés / à vous), dans le dossier --dossier.

Usage :
  python mix_spiderdance.py --dossier musiques
  python mix_spiderdance.py --dossier musiques --click

Sorties (dans le dossier courant) :
  mix_spiderdance.wav         le mix final
  mix_spiderdance_click.wav   (avec --click) le mix + un bip sur chaque temps (plus aigu sur le
                              1er temps de chaque mesure), pour vérifier à l'oreille les debut_s
  carte_temps.csv             un temps par ligne : n° de temps, mesure, temps dans la mesure,
                              instant de début (s), section, BPM
"""
import argparse
import array
import csv
import math
import os
import shutil
import subprocess
import sys
import tempfile
import wave

# ---------------------------------------------------------------------------
# CONFIGURATION DES SECTIONS : À RÉGLER À L'OREILLE
#
# fichier  : nom du fichier dans --dossier
# debut_s  : instant (en secondes, avec un POINT : 37.5) dans le morceau d'origine où commence
#            l'extrait. Il DOIT tomber sur le premier temps d'une mesure (un « 1 »).
#            Le repérer dans Audacity, puis vérifier avec --click.
# bpm      : tempo d'origine du morceau (il n'est PAS modifié, il sert à calculer la grille).
#            Valeurs relevées sur des bases de données de tempo ; Kraftwerk : 115 à 122 selon
#            les sources -> à vérifier au BPM tapper sur VOTRE fichier.
# mesures  : longueur de l'extrait, en mesures de 4 temps.
# ---------------------------------------------------------------------------
SECTIONS = [
    {"nom": "Kraftwerk - The Robots", "fichier": "the_robots.mp3", "debut_s": 64.0, "bpm": 115.8, "mesures": 16, "transition": None},
    {"nom": "Daft Punk - Around the World", "fichier": "around_the_world.mp3", "debut_s": 60.0, "bpm": 122, "mesures": 8, "transition": "rewind"},
    {"nom": "Los del Rio - Macarena", "fichier": "macarena.mp3", "debut_s": 37.2, "bpm": 102.5, "mesures": 8, "transition": "rewind"},
    {"nom": "PSY - Gangnam Style", "fichier": "gangnam_style.mp3", "debut_s": 60.0, "bpm": 132.0, "mesures": 10, "transition": "rewind"},
    {"nom": "Michael Jackson - Thriller", "fichier": "thriller.mp3", "debut_s": 112.0, "bpm": 117.5, "mesures": 16, "transition": "frein"},
]

FONDU_ENTREE_S = 0.05   # très court : le premier temps reste net
FONDU_SORTIE_S = 1.0   # pour la transition "fondu" et la fin du mix
TEMPS_TRANSITION = 6    # durée de l'effet rewind / frein, en temps (2 temps = une demi-mesure)
TAUX = 44100


def ffmpeg_ok():
    if shutil.which("ffmpeg") is None:
        sys.exit("ffmpeg introuvable. Windows : winget install Gyan.FFmpeg, puis rouvrir le terminal.")


def extraire_section(sec, dossier, sortie):
    """Découpe l'extrait SANS changer le tempo, à la durée exacte de N mesures."""
    duree = sec["mesures"] * 4 * 60.0 / sec["bpm"]
    chemin = os.path.join(dossier, sec["fichier"])
    if not os.path.exists(chemin):
        sys.exit(f"Fichier introuvable : {chemin}")
    filtres = [f"afade=t=in:d={FONDU_ENTREE_S}",
               f"apad=whole_dur={duree:.6f}",   # complète si le morceau est trop court
               f"atrim=end={duree:.6f}"]         # coupe à la durée exacte
    cmd = ["ffmpeg", "-y", "-loglevel", "error",
           "-ss", f"{sec['debut_s']:.3f}", "-t", f"{duree + 1:.3f}", "-i", chemin,
           "-af", ",".join(filtres), "-ar", str(TAUX), "-ac", "2", "-c:a", "pcm_s16le", sortie]
    subprocess.run(cmd, check=True)
    return duree


def lire_wav(chemin):
    with wave.open(chemin, "rb") as w:
        a = array.array("h")
        a.frombytes(w.readframes(w.getnframes()))
    if sys.byteorder == "big":
        a.byteswap()
    return a


def ecrire_wav(chemin, morceaux):
    with wave.open(chemin, "wb") as out:
        out.setnchannels(2)
        out.setsampwidth(2)
        out.setframerate(TAUX)
        for a in morceaux:
            if sys.byteorder == "big":
                a = a[:]
                a.byteswap()
            out.writeframes(a.tobytes())


def echantillon(src, pos):
    """Lit une trame stéréo à une position fractionnaire (interpolation linéaire)."""
    n = len(src) // 2
    pos = min(max(pos, 0.0), n - 1.001)
    i = int(pos)
    f = pos - i
    g0, d0 = src[2 * i], src[2 * i + 1]
    g1, d1 = src[2 * i + 2], src[2 * i + 3]
    return g0 + (g1 - g0) * f, d0 + (d1 - d0) * f


def appliquer_transition(a, type_transition, bpm):
    """Remplace la fin du morceau `a` (au tempo `bpm`) par l'effet. La longueur ne change pas."""
    n = len(a) // 2
    if type_transition == "fondu":
        d = min(n, int(FONDU_SORTIE_S * TAUX))
        for k in range(d):
            g = 1 - (k + 1) / d
            j = n - d + k
            a[2 * j] = int(a[2 * j] * g)
            a[2 * j + 1] = int(a[2 * j + 1] * g)
        return
    if type_transition not in ("rewind", "frein"):
        return
    d = min(n - 1, int(TEMPS_TRANSITION * 60.0 / bpm * TAUX))
    debut = n - d
    src = a[:]                       # copie : on lit l'original pendant qu'on écrit
    pos = float(debut)
    for k in range(d):
        x = k / d
        if type_transition == "rewind":
            pos -= 1.0 + 5.0 * x * x  # recule de plus en plus vite
            gain = 1.0 if x < 0.85 else (1 - x) / 0.15
        else:                         # frein
            pos += (1 - x) ** 1.6     # avance de plus en plus lentement
            gain = 1.0 - 0.6 * x if x < 0.9 else (1 - x) / 0.1 * 0.4
        g, dr = echantillon(src, pos)
        j = debut + k
        a[2 * j] = max(-32768, min(32767, int(g * gain)))
        a[2 * j + 1] = max(-32768, min(32767, int(dr * gain)))


def ajouter_click(a, temps):
    """Ajoute un bip sur chaque temps (plus aigu sur le 1er temps de chaque mesure)."""
    b = array.array("h", (v // 2 for v in a))
    n = len(b) // 2
    duree_bip = int(0.03 * TAUX)
    for t, premier in temps:
        debut = int(round(t * TAUX))
        freq = 1760.0 if premier else 880.0
        for i in range(duree_bip):
            idx = debut + i
            if idx >= n:
                break
            bip = int(9000 * math.sin(2 * math.pi * freq * i / TAUX) * (1 - i / duree_bip))
            for canal in (0, 1):
                p = idx * 2 + canal
                b[p] = max(-32768, min(32767, b[p] + bip))
    return b


def main():
    p = argparse.ArgumentParser(description="Mix SpiderDance (tempo d'origine conservé)")
    p.add_argument("--dossier", default="musiques", help="dossier contenant les fichiers audio")
    p.add_argument("--click", action="store_true", help="produire aussi une version avec un bip sur chaque temps")
    args = p.parse_args()

    ffmpeg_ok()
    tmp = tempfile.mkdtemp(prefix="spiderdance_mix_")
    sons, carte, temps_click = [], [], []
    t = 0.0
    mesure = 1
    num_temps = 1
    for i, sec in enumerate(SECTIONS):
        if sec["debut_s"] == 0.0:
            print(f"  ⚠ {sec['nom']} : debut_s vaut 0.0 -> à régler sur le 1er temps d'une mesure")
        sortie = os.path.join(tmp, f"section_{i}.wav")
        duree = extraire_section(sec, args.dossier, sortie)
        sons.append(lire_wav(sortie))
        if sec.get("transition") and i > 0:
            print(f"{'':<32} ~ transition : {sec['transition']}")
        temps_s = 60.0 / sec["bpm"]
        print(f"{sec['nom']:<32} {sec['bpm']:6.1f} BPM  mesures {mesure:>3}-{mesure + sec['mesures'] - 1:<3} "
              f"{t:6.1f} s -> {t + duree:6.1f} s   (1 temps = {temps_s * 1000:.0f} ms)")
        for m in range(sec["mesures"]):
            for k in range(4):
                instant = t + (m * 4 + k) * temps_s
                carte.append((num_temps, mesure + m, k + 1, round(instant, 3), sec["nom"], sec["bpm"]))
                temps_click.append((instant, k == 0))
                num_temps += 1
        t += duree
        mesure += sec["mesures"]

    # transitions : l'effet remplace la fin de la section précédente
    for i in range(len(sons)):
        suivante = SECTIONS[i + 1].get("transition") if i + 1 < len(sons) else "fondu"
        appliquer_transition(sons[i], suivante, SECTIONS[i]["bpm"])

    ecrire_wav("mix_spiderdance.wav", sons)
    with open("carte_temps.csv", "w", newline="", encoding="utf-8") as f:
        w = csv.writer(f, delimiter=";")
        w.writerow(["temps", "mesure", "temps_dans_mesure", "debut_s", "section", "bpm"])
        w.writerows(carte)
    if args.click:
        mix = array.array("h")
        for a in sons:
            mix.extend(a)
        ecrire_wav("mix_spiderdance_click.wav", [ajouter_click(mix, temps_click)])

    shutil.rmtree(tmp, ignore_errors=True)
    print(f"\nTotal : {mesure - 1} mesures, {num_temps - 1} temps, {t:.1f} s ({int(t // 60)} min {t % 60:04.1f} s)")
    print("Fichiers : mix_spiderdance.wav, carte_temps.csv" + (", mix_spiderdance_click.wav" if args.click else ""))


if __name__ == "__main__":
    main()