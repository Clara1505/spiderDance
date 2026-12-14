#!/usr/bin/env python3
"""
SpiderDance - lecteur de chorégraphie : joue le mix et envoie chaque mouvement aux robots,
pile sur le bon temps de la musique.

Fichiers utilisés :
  carte_temps.csv       produit par mix_spiderdance.py (instant de chaque temps du mix)
  choregraphie.csv      écrit par l'équipe, une ligne par mouvement :
                          temps;robots;commande;n;commentaire
                          33;vert;SAY_HELLO;1;We are the robots 1
                          57;tous;FLEX;1;les 3 ensemble
                        robots : un nom (vert, rose, orange), plusieurs séparés par + (vert+rose),
                        ou "tous".
  mix_spiderdance.wav   la musique

Usage :
  1) Vérifier la chorégraphie, sans robots ni musique (chevauchements, commandes inconnues) :
       python choregraphie.py --verifier
  2) Répétition « à blanc » : la musique joue et le terminal affiche chaque mouvement au
     moment où il serait envoyé (aucun robot nécessaire) :
       python choregraphie.py --a-blanc
  3) Spectacle :
       python choregraphie.py --robot vert=172.20.10.2 --robot rose=172.20.10.3 --robot orange=172.20.10.4

Options utiles :
  --avance-ms 60     envoie chaque commande 60 ms avant le temps (latence Wi-Fi + démarrage).
  --depuis 33        commence au temps 33 (la musique démarre à cet endroit) : pour répéter
                     un passage. Les robots doivent être dans la bonne position de départ.
  --sans-musique     n'envoie que les commandes (si la musique est lancée à part).
  --ignorer-absents  joue seulement les lignes des robots donnés (ex. tester le vert seul :
                     --robot vert=IP --ignorer-absents).

Le journal de chaque envoi (instant prévu, instant réel, réponse) est écrit dans
journal_choregraphie_<heure>.csv : il sert pour la fiche EXP et le rapport.

SÉCURITÉ : robots calibrés, posés au sol dans un espace dégagé, batteries pleines ;
rester à côté pour les éteindre en cas de problème.
"""
import argparse
import csv
import os
import subprocess
import sys
import threading
import time
from concurrent.futures import ThreadPoolExecutor

import requests

PORT = 2021  # port du firmware S06 (wifi.h l. 14)

# Durée d'UN mouvement (move_ms, sans le delay(300) final), mesurée le 12/12/2026 avec
# mesure_mouvements.py sur les robots 4, 10 et 15 (écart entre robots <= 7 ms).
# "~" = valeur estimée (non mesurée avec le firmware final) : prévoir de la marge.
DUREES_MS = {
    "FORWARD": 1887, "BACKWARD": 1886, "CRAB_LEFT": 1891, "CRAB_RIGHT": 1889,
    "TURN_LEFT": 4560, "TURN_RIGHT": 4564, "SAY_HELLO": 2001, "RAVE": 5646,
    "FLEX": 388, "APPLAUD_WAVE": 869, "APPLAUD_SYM": 447, "TAP_LEG": 357,
    "SPUTNIK": 1420, "SCRATCH": 2072, "SIT": 200,
    "STAND": 500,          # ~ (depuis assis : non mesuré)
    "WINGS": 2350,         # ~
    "SHURIKEN": 4600,      # ~
    "SKATER": 1100,        # ~
    "ZOUK": 1250,          # ~
}
ESTIMEES = {"STAND", "WINGS", "SHURIKEN", "SKATER", "ZOUK"}
PAUSE_FIN_MS = 300   # delay(300) après chaque commande (S06 body.h)
IGNORER_ABSENTS = False
MARGE_MS = 100       # marge de sécurité Wi-Fi entre deux mouvements d'un même robot


def lire_carte(chemin):
    if not os.path.exists(chemin):
        sys.exit(f"{chemin} introuvable : lance d'abord mix_spiderdance.py")
    with open(chemin, encoding="utf-8") as f:
        return {int(l["temps"]): (float(l["debut_s"]), l) for l in csv.DictReader(f, delimiter=";")}


def lire_choregraphie(chemin, noms_robots):
    if not os.path.exists(chemin):
        sys.exit(f"{chemin} introuvable")
    evenements = []
    with open(chemin, encoding="utf-8-sig") as f:
        for num, l in enumerate(csv.DictReader(f, delimiter=";"), 2):
            if not l.get("temps") or l["temps"].strip().startswith("#"):
                continue
            try:
                temps = int(l["temps"])
                n = int(l.get("n") or 1)
            except ValueError:
                sys.exit(f"choregraphie.csv ligne {num} : temps ou n invalide")
            cible = l["robots"].strip().lower()
            robots = list(noms_robots) if cible == "tous" else [r.strip() for r in cible.split("+")]
            if IGNORER_ABSENTS:
                robots = [r for r in robots if r in noms_robots]
                if not robots:
                    continue
            evenements.append({"ligne": num, "temps": temps, "robots": robots,
                               "commande": l["commande"].strip().upper(), "n": n,
                               "commentaire": (l.get("commentaire") or "").strip()})
    return sorted(evenements, key=lambda e: e["temps"])


def duree_commande(cmd, n):
    return n * DUREES_MS.get(cmd, 0) + PAUSE_FIN_MS


def verifier(evenements, carte, noms_robots):
    """Contrôle de faisabilité avant de lancer quoi que ce soit (M6)."""
    erreurs, alertes = [], []
    fin_robot = {r: -1.0 for r in noms_robots}
    nb_robot = {r: 0 for r in noms_robots}
    for e in evenements:
        if e["temps"] not in carte:
            erreurs.append(f"ligne {e['ligne']} : le temps {e['temps']} n'existe pas dans carte_temps.csv")
            continue
        if e["commande"] not in DUREES_MS:
            erreurs.append(f"ligne {e['ligne']} : commande inconnue {e['commande']}")
            continue
        debut = carte[e["temps"]][0]
        duree = duree_commande(e["commande"], e["n"]) / 1000
        if e["commande"] in ESTIMEES:
            alertes.append(f"ligne {e['ligne']} : durée de {e['commande']} estimée, pas mesurée")
        for r in e["robots"]:
            if r not in fin_robot:
                erreurs.append(f"ligne {e['ligne']} : robot inconnu « {r} » (connus : {', '.join(noms_robots)})")
                continue
            if debut < fin_robot[r] + MARGE_MS / 1000:
                manque = (fin_robot[r] + MARGE_MS / 1000 - debut) * 1000
                erreurs.append(f"ligne {e['ligne']} : {r} n'a pas fini son mouvement précédent au temps "
                               f"{e['temps']} (il manque {manque:.0f} ms)")
            fin_robot[r] = debut + duree
            nb_robot[r] += 1
    fin_mix = max(v[0] for v in carte.values())
    for r, fin in fin_robot.items():
        if fin > fin_mix + 1:
            alertes.append(f"{r} danse encore {fin - fin_mix:.1f} s après le dernier temps du mix")
    for r, nb in nb_robot.items():
        if nb > 60:
            alertes.append(f"{r} : {nb} mouvements (des plantages ont été vus vers 80-100 mouvements "
                           f"depuis l'allumage : batterie pleine obligatoire)")
    return erreurs, alertes, nb_robot


def lancer_musique(fichier, depuis_s):
    """Windows : ffplay si disponible (permet de démarrer au milieu), sinon winsound."""
    if subprocess.run(["where" if os.name == "nt" else "which", "ffplay"],
                      capture_output=True).returncode == 0:
        return subprocess.Popen(["ffplay", "-nodisp", "-autoexit", "-loglevel", "quiet",
                                 "-ss", f"{depuis_s:.3f}", fichier])
    if os.name == "nt" and depuis_s == 0:
        import winsound
        winsound.PlaySound(fichier, winsound.SND_FILENAME | winsound.SND_ASYNC)
        return None
    sys.exit("Impossible de jouer la musique (ffplay introuvable). Utilise --sans-musique.")


def main():
    p = argparse.ArgumentParser(description="Lecteur de chorégraphie SpiderDance")
    p.add_argument("--robot", action="append", default=[], help="nom=IP, ex. vert=172.20.10.2 (répéter)")
    p.add_argument("--choregraphie", default="choregraphie.csv")
    p.add_argument("--carte", default="carte_temps.csv")
    p.add_argument("--musique", default="mix_spiderdance.wav")
    p.add_argument("--port", type=int, default=PORT)
    p.add_argument("--avance-ms", type=float, default=60.0, help="envoi anticipé (latence)")
    p.add_argument("--decalage-musique-ms", type=float, default=0.0,
                   help="retard de démarrage de la musique à compenser (si les robots sont en avance)")
    p.add_argument("--depuis", type=int, default=1, help="temps de départ")
    p.add_argument("--verifier", action="store_true", help="contrôle seulement, puis quitte")
    p.add_argument("--a-blanc", action="store_true", help="musique + affichage, sans robots")
    p.add_argument("--sans-musique", action="store_true")
    p.add_argument("--ignorer-absents", action="store_true",
                   help="joue seulement les lignes des robots donnés avec --robot (test d'un robot seul)")
    args = p.parse_args()
    global IGNORER_ABSENTS
    IGNORER_ABSENTS = args.ignorer_absents

    robots = {}
    for r in args.robot:
        nom, _, ip = r.partition("=")
        robots[nom.strip().lower()] = ip.strip()
    noms = list(robots) if robots else ["vert", "rose", "orange"]

    carte = lire_carte(args.carte)
    evenements = lire_choregraphie(args.choregraphie, noms)
    erreurs, alertes, nb = verifier(evenements, carte, noms)
    print(f"Chorégraphie : {len(evenements)} lignes ; mouvements par robot : "
          + ", ".join(f"{r} {n}" for r, n in nb.items()))
    for a in alertes:
        print("  ⚠", a)
    for e in erreurs:
        print("  ✗", e)
    if erreurs:
        sys.exit("\nChorégraphie NON jouable : corriger les erreurs ci-dessus.")
    print("  ✓ aucun chevauchement de mouvements")
    if args.verifier:
        return

    if args.depuis not in carte:
        sys.exit(f"--depuis {args.depuis} : temps inexistant")
    t_depart = carte[args.depuis][0]
    a_jouer = [e for e in evenements if e["temps"] >= args.depuis]

    if not args.a_blanc:
        if not robots:
            sys.exit("Indiquer les robots : --robot vert=IP --robot rose=IP --robot orange=IP")
        sessions = {}
        for nom, ip in robots.items():
            s = requests.Session()
            s.trust_env = False
            try:
                s.get(f"http://{ip}:{args.port}/api/health", timeout=3).raise_for_status()
                print(f"  ✓ {nom} ({ip}) répond")
            except requests.RequestException:
                sys.exit(f"  ✗ {nom} ({ip}) ne répond pas : vérifier qu'il est allumé et sur le réseau")
            sessions[nom] = s

    input("\nRobots en position ? Appuie sur Entrée pour lancer (3 s de décompte)...")
    for i in (3, 2, 1):
        print(f"  {i}...")
        time.sleep(1)

    journal = []
    verrou = threading.Lock()
    hors_ligne = {nom: False for nom in noms}
    # Un fil d'envoi PAR robot : un robot qui ne répond plus ne retarde jamais les autres.
    fils = {nom: ThreadPoolExecutor(max_workers=1) for nom in noms}

    def noter(nom, cmd, n, prevu, envoi, reponse, statut):
        with verrou:
            journal.append([nom, cmd, n, round(prevu, 3), round(envoi, 3),
                            round(reponse, 3) if reponse is not None else "", statut])

    def surveiller(nom):
        """Robot perdu : on l'interroge chaque seconde jusqu'à ce qu'il revienne."""
        while hors_ligne[nom] and not fin.is_set():
            try:
                sessions[nom].get(f"http://{robots[nom]}:{args.port}/api/health", timeout=(0.5, 1))
                hors_ligne[nom] = False
                print(f"    ✓ {nom} est revenu ({time.perf_counter() - t0:.1f} s) : il reprend au mouvement suivant")
            except requests.RequestException:
                time.sleep(1)

    def envoyer(nom, cmd, n, prevu):
        envoi = time.perf_counter() - t0
        if hors_ligne[nom]:
            noter(nom, cmd, n, prevu, envoi, None, "ignoré (robot hors ligne)")
            return
        try:
            # connexion : 0,5 s max ; réponse : 3 s max
            r = sessions[nom].get(f"http://{robots[nom]}:{args.port}/api/command",
                                  params={"cmd": cmd, "n": n}, timeout=(0.5, 3))
            statut = str(r.status_code)
        except requests.RequestException as exc:
            statut = f"erreur {exc.__class__.__name__}"
        reponse = time.perf_counter() - t0
        noter(nom, cmd, n, prevu, envoi, reponse, statut)
        if statut != "200" and not hors_ligne[nom]:
            hors_ligne[nom] = True
            print(f"    ✗ {nom} ne répond plus ({statut}) : ses mouvements sont sautés en attendant son retour")
            threading.Thread(target=surveiller, args=(nom,), daemon=True).start()

    fin = threading.Event()
    lecteur = None
    pre_roll = min(1.0, t_depart)   # 1 s de musique avant le temps de départ (avec --depuis)
    if not args.sans_musique:
        lecteur = lancer_musique(args.musique, t_depart - pre_roll)
    t0 = time.perf_counter() + args.decalage_musique_ms / 1000 - (t_depart - pre_roll)

    try:
        for e in a_jouer:
            instant, ligne = carte[e["temps"]]
            cible = t0 + instant - args.avance_ms / 1000
            attente = cible - time.perf_counter()
            if attente > 0:
                time.sleep(attente)
            print(f"{instant:7.2f}s  temps {e['temps']:>3} (mesure {ligne['mesure']}.{ligne['temps_dans_mesure']})  "
                  f"{'+'.join(e['robots']):<18} {e['commande']}"
                  + (f" x{e['n']}" if e["n"] > 1 else "") + (f"   // {e['commentaire']}" if e["commentaire"] else ""))
            if not args.a_blanc:
                for nom in e["robots"]:
                    fils[nom].submit(envoyer, nom, e["commande"], e["n"], instant)
        for f in fils.values():
            f.shutdown(wait=True)
        if lecteur:
            lecteur.wait()
    except KeyboardInterrupt:
        print("\nArrêt demandé.")
        if lecteur:
            lecteur.terminate()
        for f in fils.values():
            f.shutdown(wait=False, cancel_futures=True)
    fin.set()

    if journal:
        nom_journal = f"journal_choregraphie_{time.strftime('%H%M%S')}.csv"
        with open(nom_journal, "w", newline="", encoding="utf-8") as f:
            w = csv.writer(f, delimiter=";")
            w.writerow(["robot", "commande", "n", "prevu_s", "envoi_s", "reponse_s", "statut"])
            w.writerows(sorted(journal, key=lambda x: x[4]))
        print(f"\nJournal : {nom_journal}")


if __name__ == "__main__":
    main()