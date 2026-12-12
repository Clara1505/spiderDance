#!/usr/bin/env python3
import argparse
import threading
import time

import requests

DEFAULT_PORT = 2021
TIMEOUT = 15


def parse_step(text):
    name, _, count = text.partition(":")
    return name.upper(), int(count) if count else 1


def send(host, port, cmd, n, barrier, start, results, index):
    session = requests.Session()
    session.trust_env = False
    url = f"http://{host}:{port}/api/command"
    barrier.wait()
    sent = time.perf_counter()
    try:
        response = session.get(url, params={"cmd": cmd, "n": n}, timeout=TIMEOUT)
        status = str(response.status_code)
    except requests.RequestException as exc:
        status = f"erreur ({exc.__class__.__name__})"
    received = time.perf_counter()
    results[index] = (host, (sent - start[0]) * 1000, (received - start[0]) * 1000, status)


def run_step(hosts, port, cmd, n):
    barrier = threading.Barrier(len(hosts) + 1)
    results = [None] * len(hosts)
    start = [0.0]
    threads = [
        threading.Thread(target=send, args=(host, port, cmd, n, barrier, start, results, i))
        for i, host in enumerate(hosts)
    ]
    for thread in threads:
        thread.start()
    start[0] = time.perf_counter()
    barrier.wait()
    for thread in threads:
        thread.join()

    print(f"\n{cmd} n={n}")
    print(f"{'robot':<18}{'envoi (ms)':>12}{'réponse (ms)':>14}  statut")
    for host, sent, received, status in results:
        print(f"{host:<18}{sent:>12.1f}{received:>14.1f}  {status}")
    sent_times = [r[1] for r in results]
    received_times = [r[2] for r in results]
    print(f"écart entre robots : envoi {max(sent_times) - min(sent_times):.1f} ms, "
          f"réponse {max(received_times) - min(received_times):.1f} ms")
    return all(r[3] == "200" for r in results)


def main():
    parser = argparse.ArgumentParser(description="Envoie la même commande à plusieurs robots en même temps")
    parser.add_argument("--robots", nargs="+", required=True, help="Adresses IP des robots")
    parser.add_argument("--port", type=int, default=DEFAULT_PORT)
    parser.add_argument("--pause", type=float, default=5.0, help="Secondes d'attente entre deux étapes")
    parser.add_argument("steps", nargs="+", help="Étapes au format COMMANDE ou COMMANDE:n, ex. STAND FORWARD:2 SIT")
    args = parser.parse_args()

    ok = True
    for i, step in enumerate(args.steps):
        cmd, n = parse_step(step)
        ok = run_step(args.robots, args.port, cmd, n) and ok
        if i < len(args.steps) - 1:
            time.sleep(args.pause)
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())