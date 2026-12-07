#!/usr/bin/env python3
import argparse
import sys
from typing import Any

import requests


DEFAULT_HOST = "192.168.1.86"
DEFAULT_PORT = 2020
DEFAULT_TIMEOUT = 15


def build_base_url(host: str, port: int) -> str:
    return f"http://{host}:{port}"


def send_command(host: str, port: int, cmd: str, n: int | None = None) -> dict[str, Any]:
    url = f"{build_base_url(host, port)}/api/command"
    params: dict[str, Any] = {"cmd": cmd}

    if n is not None:
        params["n"] = n

    response = requests.get(url, params=params, timeout=DEFAULT_TIMEOUT)
    response.raise_for_status()
    return response.json()


def healthcheck(host: str, port: int) -> dict[str, Any]:
    url = f"{build_base_url(host, port)}/api/health"
    response = requests.get(url, timeout=DEFAULT_TIMEOUT)
    response.raise_for_status()
    return response.json()


def main() -> int:
    parser = argparse.ArgumentParser(description="CLI de contrôle du robot araignée via HTTP")
    parser.add_argument("--host", default=DEFAULT_HOST, help="IP ou hostname de la carte")
    parser.add_argument("--port", type=int, default=DEFAULT_PORT, help="Port HTTP")

    subparsers = parser.add_subparsers(dest="action", required=True)

    subparsers.add_parser("health", help="Teste l'API")

    cmd_parser = subparsers.add_parser("cmd", help="Envoie une commande")
    cmd_parser.add_argument("command", help="Nom de la commande, ex: STAND, FORWARD, TURN_LEFT")
    cmd_parser.add_argument("-n", "--count", type=int, default=None, help="Paramètre numérique optionnel")

    args = parser.parse_args()

    try:
      if args.action == "health":
          result = healthcheck(args.host, args.port)
      elif args.action == "cmd":
          result = send_command(args.host, args.port, args.command, args.count)
      else:
          parser.error("Action non supportée")
          return 2

      print(result)
      return 0

    except requests.RequestException as exc:
        print(f"Erreur réseau: {exc}", file=sys.stderr)
        return 1
    except Exception as exc:
        print(f"Erreur: {exc}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main())