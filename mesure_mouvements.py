#!/usr/bin/env python3
"""
SpiderDance - mesure de la durée de chaque mouvement d'une araignée, 100 % Wi-Fi.

Prérequis :
  - firmware S06 en mode WIFI, avec les fichiers modifiés trajectory.h, body.h et wifi.cpp
    (route GET /api/timing) ;
  - PC et robot sur le même réseau. Aucun câble USB nécessaire.
  python -m pip install requests

Usage :
  python mesure_mouvements.py --ip <IP_DU_ROBOT> --spider-id 15
  python mesure_mouvements.py --ip <IP_DU_ROBOT> --spider-id 15 --depuis BACKWARD
  python mesure_mouvements.py --ip <IP_DU_ROBOT> --spider-id 15 --seulement FORWARD,SAY_HELLO

Les mesures sont AJOUTÉES à mesures_spider<ID>.csv (jamais écrasées).
Si le robot ne répond plus, le script attend qu'il revienne et refait l'essai.
"""
import argparse
import csv
import os
import statistics
import time

import requests

# Mouvements à mesurer (commandes de l'API Wi-Fi, S06 wifi.cpp)
COMMANDES = ["STAND", "FORWARD", "BACKWARD", "TURN_LEFT", "TURN_RIGHT", "CRAB_LEFT",
             "CRAB_RIGHT", "SAY_HELLO", "RAVE", "FLEX", "APPLAUD_WAVE", "APPLAUD_SYM",
             "TAP_LEG", "SPUTNIK", "SCRATCH", "WINGS", "SHURIKEN", "SKATER", "ZOUK", "SIT"]

MESURE_118_BPM_MS = 4 * 60000 / 118  # une mesure de 4 temps à 118 BPM ≈ 2034 ms


class RobotPerdu(Exception):
    pass


def get_json(url, params=None, timeout=15):
    try:
        r = requests.get(url, params=params, timeout=timeout)
        return r.json()
    except (requests.exceptions.RequestException, ValueError) as e:
        raise RobotPerdu(str(e)) from e


def attendre_robot(base, max_s=120):
    """Attend que /api/health réponde de nouveau (redémarrage ou reconnexion Wi-Fi)."""
    print("  Robot injoignable : vérifie qu'il est allumé. J'attends qu'il revienne...")
    fin = time.time() + max_s
    while time.time() < fin:
        try:
            requests.get(f"{base}/health", timeout=3).raise_for_status()
            print("  Robot de retour.")
            time.sleep(3)
            return True
        except requests.exceptions.RequestException:
            time.sleep(2)
    return False


def executer(base, cmd, n, timeout_s=60.0):
    """Envoie la commande et attend la fin du mouvement. Renvoie le JSON de /api/timing."""
    seq_avant = get_json(f"{base}/timing")["seq"]
    get_json(f"{base}/command", params={"cmd": cmd, "n": n}, timeout=10)
    time.sleep(1.0)  # laisser démarrer le mouvement avant d'interroger
    fin = time.time() + timeout_s
    while time.time() < fin:
        t = get_json(f"{base}/timing")  # le robot répond une fois le mouvement fini
        if t["seq"] > seq_avant:
            return t
        time.sleep(0.5)
    raise RobotPerdu("fin du mouvement non détectée")


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--ip", required=True)
    p.add_argument("--port", type=int, default=2021)  # port du firmware S06 (wifi.h l. 14)
    p.add_argument("--spider-id", default="X")
    p.add_argument("--repetitions", type=int, default=5)
    p.add_argument("--n", type=int, default=1, help="valeur de n envoyée à chaque commande")
    p.add_argument("--depuis", help="reprendre à partir de cette commande (ex. BACKWARD)")
    p.add_argument("--seulement", help="liste de commandes séparées par des virgules")
    args = p.parse_args()

    commandes = COMMANDES
    if args.seulement:
        commandes = [c.strip().upper() for c in args.seulement.split(",")]
    elif args.depuis:
        commandes = COMMANDES[COMMANDES.index(args.depuis.upper()):]

    base = f"http://{args.ip}:{args.port}/api"
    if not attendre_robot(base, max_s=30):
        raise SystemExit("Robot injoignable : vérifie l'IP et qu'il est allumé.")
    try:
        get_json(f"{base}/timing")
    except RobotPerdu:
        raise SystemExit("La route /api/timing ne répond pas : le firmware modifié est-il bien téléversé ?")

    fichier = f"mesures_spider{args.spider_id}.csv"
    nouveau = not os.path.exists(fichier)
    resume = []

    with open(fichier, "a", newline="") as f:
        w = csv.writer(f, delimiter=";")
        if nouveau:
            w.writerow(["spider_id", "commande", "n", "essai", "move_ms", "total_ms", "heure"])
        for cmd in commandes:
            totaux = []
            essai = 1
            echecs = 0
            while essai <= args.repetitions:
                try:
                    t = executer(base, cmd, args.n)
                except RobotPerdu as e:
                    echecs += 1
                    print(f"{cmd} essai {essai} : échec ({e})")
                    if echecs >= 3 or not attendre_robot(base):
                        raise SystemExit(f"Arrêt. Relance avec : --depuis {cmd}")
                    continue  # refaire le même essai
                w.writerow([args.spider_id, cmd, args.n, essai, t["move_ms"], t["total_ms"],
                            time.strftime("%H:%M:%S")])
                f.flush()
                totaux.append(t["total_ms"])
                print(f"{cmd:<14} essai {essai} : mouvement {t['move_ms']} ms, total {t['total_ms']} ms")
                essai += 1
            if cmd not in ("STAND", "SIT"):
                try:
                    executer(base, "STAND", 1)  # revenir à une pose connue
                except RobotPerdu:
                    attendre_robot(base)
            if totaux:
                resume.append((cmd, statistics.mean(totaux),
                               statistics.pstdev(totaux) if len(totaux) > 1 else 0.0))

    print(f"\nRésultats ajoutés à : {fichier}")
    print(f"\n{'commande':<14} {'moyenne':>9} {'écart-type':>11} {'mesures à 118 BPM':>18}")
    for cmd, moy, ecart in resume:
        print(f"{cmd:<14} {moy:>7.0f} ms {ecart:>8.0f} ms {moy / MESURE_118_BPM_MS:>15.2f}")


if __name__ == "__main__":
    main()
