#!/usr/bin/env python3
import argparse
import csv
import statistics
import threading
import time
from datetime import datetime

import requests


def poll(name, ip, port, duration, interval, timeout, start, rows, lock):
    url = f"http://{ip}:{port}/api/health"
    while time.perf_counter() - start < duration:
        t = time.perf_counter()
        try:
            response = requests.get(url, timeout=timeout, headers={"Connection": "close"},
                                    proxies={"http": None, "https": None})
            status = str(response.status_code)
        except requests.RequestException as exc:
            status = exc.__class__.__name__
        rtt = (time.perf_counter() - t) * 1000
        with lock:
            rows.append((name, round(t - start, 3), round(rtt, 1), status))
        time.sleep(max(0.0, interval - (time.perf_counter() - t)))


def is_up(ip, port, timeout):
    try:
        response = requests.get(f"http://{ip}:{port}/api/health", timeout=timeout,
                                headers={"Connection": "close"}, proxies={"http": None, "https": None})
        return response.status_code == 200
    except requests.RequestException:
        return False


def wait_for_robots(robots, port, timeout, max_wait):
    pending = dict(robots)
    start = time.perf_counter()
    while pending:
        for name, ip in list(pending.items()):
            if is_up(ip, port, timeout):
                print(f"  ✓ {name} ({ip}) répond après {time.perf_counter() - start:.1f} s")
                del pending[name]
        if not pending:
            return []
        if time.perf_counter() - start >= max_wait:
            return sorted(pending)
        time.sleep(1)
    return []


def percentile(values, p):
    values = sorted(values)
    return values[min(len(values) - 1, int(round(p / 100 * (len(values) - 1))))]


def longest_outage(samples):
    longest, current_start = 0.0, None
    for t, ok in samples:
        if not ok and current_start is None:
            current_start = t
        elif ok and current_start is not None:
            longest = max(longest, t - current_start)
            current_start = None
    if current_start is not None:
        longest = max(longest, samples[-1][0] - current_start)
    return longest


def main():
    parser = argparse.ArgumentParser(description="Mesure la latence et les pertes de connexion vers chaque robot")
    parser.add_argument("--robot", action="append", required=True, help="nom=IP, à répéter")
    parser.add_argument("--port", type=int, default=2021)
    parser.add_argument("--duree", type=float, default=60.0, help="Durée de la mesure en secondes")
    parser.add_argument("--intervalle", type=float, default=0.25, help="Secondes entre deux requêtes par robot")
    parser.add_argument("--timeout", type=float, default=1.0)
    parser.add_argument("--attente", type=float, default=30.0,
                        help="Secondes maximum pour que tous les robots répondent avant la mesure")
    parser.add_argument("--forcer", action="store_true", help="Lancer la mesure même si un robot ne répond pas")
    args = parser.parse_args()

    robots = dict(entry.split("=", 1) for entry in args.robot)
    print(f"Vérification des robots (jusqu'à {args.attente:.0f} s)...")
    missing = wait_for_robots(robots, args.port, args.timeout, args.attente)
    if missing:
        for name in missing:
            print(f"  ✗ {name} ({robots[name]}) ne répond pas : vérifier le moniteur série (IP, « HTTP API ready »)")
        if not args.forcer:
            print("Mesure annulée. Relancer quand tous les robots répondent, ou ajouter --forcer.")
            return 1
    print(f"Mesure pendant {args.duree:.0f} s...")
    rows, lock = [], threading.Lock()
    start = time.perf_counter()
    threads = [
        threading.Thread(target=poll, args=(name, ip, args.port, args.duree, args.intervalle,
                                            args.timeout, start, rows, lock))
        for name, ip in robots.items()
    ]
    for thread in threads:
        thread.start()
    for thread in threads:
        thread.join()

    path = f"latence_{datetime.now():%H%M%S}.csv"
    with open(path, "w", newline="", encoding="utf-8") as f:
        writer = csv.writer(f, delimiter=";")
        writer.writerow(["robot", "t_s", "rtt_ms", "statut"])
        writer.writerows(sorted(rows, key=lambda r: (r[0], r[1])))

    print(f"{'robot':<10}{'requêtes':>9}{'pertes':>9}{'médiane':>10}{'p95':>8}{'max':>8}{'coupure max':>13}")
    for name in robots:
        mine = sorted((r for r in rows if r[0] == name), key=lambda r: r[1])
        ok = [r[2] for r in mine if r[3] == "200"]
        lost = len(mine) - len(ok)
        outage = longest_outage([(r[1], r[3] == "200") for r in mine])
        if ok:
            print(f"{name:<10}{len(mine):>9}{100 * lost / len(mine):>8.0f}%{statistics.median(ok):>8.0f}ms"
                  f"{percentile(ok, 95):>6.0f}ms{max(ok):>6.0f}ms{outage:>11.1f} s")
        else:
            print(f"{name:<10}{len(mine):>9}{'100':>8}%{'-':>10}{'-':>8}{'-':>8}{outage:>11.1f} s")
    print(f"\nDétail : {path}")


if __name__ == "__main__":
    raise SystemExit(main())