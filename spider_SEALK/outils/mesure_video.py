#!/usr/bin/env python3
import argparse
import collections
import csv
import statistics

import cv2
import numpy as np

COULEURS_HSV = {
    "orange": ((3, 120, 120), (18, 255, 255)),
    "rose": ((155, 90, 90), (178, 255, 255)),
    "vert": ((35, 90, 90), (80, 255, 255)),
}
DUREES_MS = {
    "FORWARD": 1887, "BACKWARD": 1886, "CRAB_LEFT": 1891, "CRAB_RIGHT": 1889,
    "TURN_LEFT": 4560, "TURN_RIGHT": 4564, "SAY_HELLO": 2001, "RAVE": 5646,
    "FLEX": 388, "APPLAUD_WAVE": 869, "APPLAUD_SYM": 447, "TAP_LEG": 357,
    "SPUTNIK": 1420, "SCRATCH": 2072, "SIT": 200, "STAND": 500,
    "WINGS": 2350, "SHURIKEN": 4600, "SKATER": 1100, "ZOUK": 1250,
}
MARCHE = {"FORWARD", "BACKWARD", "CRAB_LEFT", "CRAB_RIGHT", "TURN_LEFT", "TURN_RIGHT"}


def signaux(video, positions, demi_largeurs):
    cap = cv2.VideoCapture(video)
    fps = cap.get(cv2.CAP_PROP_FPS)
    noyau = np.ones((5, 5), np.uint8)
    centres = {k: tuple(map(float, v)) for k, v in positions.items()}
    masques_prec, gris_prec = {}, None
    sortie = {k: [] for k in positions}
    while True:
        ok, image = cap.read()
        if not ok:
            break
        hsv = cv2.cvtColor(image, cv2.COLOR_BGR2HSV)
        gris = cv2.cvtColor(image, cv2.COLOR_BGR2GRAY)
        h, w = gris.shape
        for k in positions:
            bas, haut = COULEURS_HSV[k]
            masque = cv2.inRange(hsv, np.array(bas), np.array(haut))
            cx, cy = centres[k]
            d = demi_largeurs[k]
            x0, x1 = int(max(0, cx - d)), int(min(w, cx + d))
            y0, y1 = int(max(0, cy - 0.8 * d)), int(min(h, cy + 0.8 * d))
            zone = masque[y0:y1, x0:x1]
            ys, xs = np.nonzero(zone)
            if len(xs) > 30:
                centres[k] = (0.8 * cx + 0.2 * (xs.mean() + x0), 0.8 * cy + 0.2 * (ys.mean() + y0))
            valeur = 0
            if k in masques_prec:
                union = cv2.dilate(zone | masques_prec[k][y0:y1, x0:x1], noyau, iterations=2)
                diff = cv2.absdiff(gris[y0:y1, x0:x1], gris_prec[y0:y1, x0:x1])
                diff[union == 0] = 0
                valeur = int((diff > 18).sum())
            sortie[k].append(valeur)
            masques_prec[k] = masque
        gris_prec = gris
    lisse = {k: np.convolve(np.array(v, float), np.ones(3) / 3, "same") for k, v in sortie.items()}
    return lisse, fps


def lire_journal(chemin):
    with open(chemin, encoding="utf-8") as f:
        return list(csv.DictReader(f, delimiter=";"))


def caler(signal, fps, journal, robots, plage):
    n = len(next(iter(signal.values())))
    activite = {k: (s - s.mean()) / s.std() for k, s in signal.items()}

    def occupe(k, decalage):
        b = np.zeros(n)
        for r in journal:
            if r["robot"] != k:
                continue
            t0 = float(r["reponse_s"]) + decalage
            t1 = t0 + int(r["n"]) * DUREES_MS.get(r["commande"], 0) / 1000
            b[max(0, int(t0 * fps)):max(0, int(t1 * fps))] = 1
        return b - b.mean()

    essais = np.arange(plage[0], plage[1], 1 / fps)
    scores = [sum(float(np.dot(activite[k], occupe(k, d))) for k in robots) for d in essais]
    return float(essais[int(np.argmax(scores))])


def decalages(signal, fps, journal, robots, decalage, reference, correlation_min):
    groupes = collections.defaultdict(dict)
    for r in journal:
        groupes[(r["prevu_s"], r["commande"])][r["robot"]] = r

    def morceau(k, t0, t1):
        s = signal[k][int(t0 * fps):int(t1 * fps)]
        s = s - s.mean()
        norme = np.linalg.norm(s)
        return s / norme if norme > 0 else s

    resultats = []
    for (prevu, commande), lignes in sorted(groupes.items(), key=lambda x: float(x[0][0])):
        if set(lignes) != set(robots):
            continue
        t = np.mean([float(r["reponse_s"]) for r in lignes.values()]) + decalage
        duree = int(lignes[reference]["n"]) * DUREES_MS.get(commande, 1000) / 1000
        t0, t1 = t - 0.3, t + duree + 0.3
        ref = morceau(reference, t0, t1)

        def corr(k, l):
            a = morceau(k, t0 + l / fps, t1 + l / fps)
            m = min(len(a), len(ref))
            return float(np.dot(a[:m], ref[:m]))

        retards, qualites = {reference: 0.0}, {}
        for k in robots:
            if k == reference:
                continue
            l = max(range(-15, 16), key=lambda x: corr(k, x))
            y0, y1, y2 = corr(k, l - 1), corr(k, l), corr(k, l + 1)
            den = y0 - 2 * y1 + y2
            retards[k] = (l + (0.5 * (y0 - y2) / den if den else 0)) / fps * 1000
            qualites[k] = y1
        ecart = max(retards.values()) - min(retards.values())
        resultats.append({
            "prevu_s": float(prevu), "commande": commande, "retards_ms": retards,
            "correlation": min(qualites.values()), "ecart_ms": ecart,
            "retenu": min(qualites.values()) >= correlation_min,
        })
    return resultats


def main():
    p = argparse.ArgumentParser(description="Décalage entre robots mesuré sur une vidéo en plan fixe")
    p.add_argument("video")
    p.add_argument("journal", help="journal_choregraphie_<heure>.csv du même passage")
    p.add_argument("--robot", action="append", required=True,
                   help="nom=x,y,demi_largeur : position du robot sur la 1re image, en pixels")
    p.add_argument("--reference", default=None)
    p.add_argument("--plage", type=float, nargs=2, default=(-5.0, 10.0),
                   help="décalage vidéo - journal à explorer, en secondes")
    p.add_argument("--correlation-min", type=float, default=0.6)
    p.add_argument("--milieu", type=float, default=60.0, help="instant (s) qui sépare les deux moitiés")
    p.add_argument("--sortie", default="mesure_video.csv")
    a = p.parse_args()

    positions, demi = {}, {}
    for r in a.robot:
        nom, valeurs = r.split("=")
        x, y, d = (float(v) for v in valeurs.split(","))
        positions[nom], demi[nom] = (x, y), d
    robots = list(positions)
    reference = a.reference or robots[0]

    signal, fps = signaux(a.video, positions, demi)
    journal = [r for r in lire_journal(a.journal) if r["robot"] in robots and r["statut"] == "200"]
    decalage = caler(signal, fps, journal, robots, a.plage)
    print(f"{fps:.0f} images/s ; instant vidéo = instant du journal + {decalage:.3f} s")

    res = decalages(signal, fps, journal, robots, decalage, reference, a.correlation_min)
    with open(a.sortie, "w", newline="", encoding="utf-8") as f:
        w = csv.writer(f, delimiter=";")
        w.writerow(["prevu_s", "commande"] + [f"retard_{k}_ms" for k in robots] + ["ecart_ms", "correlation", "retenu"])
        for r in res:
            w.writerow([r["prevu_s"], r["commande"]] + [round(r["retards_ms"][k]) for k in robots]
                       + [round(r["ecart_ms"]), round(r["correlation"], 2), int(r["retenu"])])

    gardes = [r for r in res if r["retenu"]]
    if not gardes:
        print("Aucun mouvement retenu")
        return
    e = sorted(r["ecart_ms"] for r in gardes)
    print(f"{len(gardes)} mouvements retenus sur {len(res)}")
    print(f"écart premier-dernier robot : médiane {statistics.median(e):.0f} ms, maximum {max(e):.0f} ms")
    for nom, test in (("marche", lambda c: c in MARCHE), ("sur place", lambda c: c not in MARCHE)):
        x = [r["ecart_ms"] for r in gardes if test(r["commande"])]
        if x:
            print(f"  {nom} : {len(x)} mouvements, médiane {statistics.median(x):.0f} ms")
    moitie = a.milieu
    for nom, test in (("1re moitié", lambda t: t < moitie), ("2e moitié", lambda t: t >= moitie)):
        x = [r["ecart_ms"] for r in gardes if test(r["prevu_s"])]
        if x:
            print(f"  {nom} : médiane {statistics.median(x):.0f} ms")
    print(f"Détail : {a.sortie}")


if __name__ == "__main__":
    main()
