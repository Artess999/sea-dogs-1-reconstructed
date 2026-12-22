#!/usr/bin/env python3
"""Maintain the per-method queue of game functions still below 100%.

The queue is a JSON file (default ``reports/method-queue.json``) plus a
Markdown table view beside it (``reports/method-queue.md``) listing unfinished
items (``done: false``).  It is rebuilt from the canonical ``--nolib`` reports
(``reports/reccmp/<Target>.json``) and sorted from the highest match to the
lowest; the next method is the first item that is neither ``taken`` nor
``done`` from a module without an active ``taken: true, done: false`` method.

By default a row is considered finished when reccmp marks it ``effective`` (the
project accuracy metric), so effective rows are not listed.  ``--matching``
switches the queue to raw ``matching`` instead and includes those rows with
their raw percentage.

On every refresh, ``taken`` and ``done`` are preserved by ``module:address``
for rows that remain below 100; rows that reached 100 or disappeared from the
reports are removed.  A method that regresses later comes back with both flags
false.  ``take-next`` sets ``taken`` at the start of work; ``done`` is set at
the end when the method is still below 100.  A missing canonical report (an
exact/closed module) contributes no rows; a malformed report aborts without
changing the queue.

Usage (from the repository root)::

    python tools/recon/method_queue.py refresh
    python tools/recon/method_queue.py refresh --matching
    python tools/recon/method_queue.py next
    python tools/recon/method_queue.py take-next
    python tools/recon/method_queue.py done TOUCH:0x100011f0
    python tools/recon/method_queue.py mark TOUCH:0x100011f0
    python tools/recon/method_queue.py mark TOUCH:0x100011f0 --untaken

Exit codes: 0 success, 1 no next item or operational error, 2 usage error.
"""

from __future__ import annotations

import argparse
import contextlib
import hashlib
import json
import os
import sys
import tempfile
import time
from pathlib import Path
from typing import Iterable

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))

import regress  # noqa: E402

QUEUE_VERSION = 1
DEFAULT_METRIC = "effective"


class QueueError(RuntimeError):
    """A report or queue file could not be read or updated."""


def canonical_modules(root: Path) -> list[str]:
    directory = root / "reccmp" / "annotations"
    modules = sorted(path.stem for path in directory.glob("*.cpp"))
    if not modules:
        raise QueueError(f"no canonical annotation targets under {directory}")
    return modules


def load_queue(path: Path) -> dict:
    """Read the queue, or return an empty queue when the file does not exist."""
    try:
        text = path.read_text(encoding="utf-8")
    except FileNotFoundError:
        return {"version": QUEUE_VERSION, "metric": DEFAULT_METRIC, "items": []}
    except OSError as error:
        raise QueueError(f"cannot read queue {path}: {error}") from error
    try:
        document = json.loads(text)
    except ValueError as error:
        raise QueueError(f"{path}: invalid JSON: {error}") from error
    if not isinstance(document, dict) or not isinstance(document.get("items"), list):
        raise QueueError(f"{path}: queue must be an object with an 'items' array")
    for index, item in enumerate(document["items"]):
        if not isinstance(item, dict) or not isinstance(item.get("id"), str):
            raise QueueError(f"{path}: queue item {index} has no string id")
    return document


def _cell(value: object) -> str:
    return str(value).replace("|", "\\|").replace("\r", " ").replace("\n", " ")


def render_markdown(queue: dict) -> str:
    """Render unfinished items as a compact Markdown table for chat input."""
    lines = [
        "| module | name | matching | effective | taken |",
        "|---|---|---:|---|---|",
    ]
    for item in queue["items"]:
        if item.get("done", False):
            continue
        lines.append(
            "| %s | %s | %.2f%% | %s | %s |"
            % (
                _cell(item["module"]),
                _cell(item["name"]),
                100.0 * item["matching"],
                "yes" if item["effective"] else "no",
                "yes" if item.get("taken", False) else "no",
            )
        )
    return "\n".join(lines) + "\n"


def _write_atomic(path: Path, text: str) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    temporary = path.with_name(path.name + ".tmp")
    try:
        temporary.write_text(text, encoding="utf-8")
        os.replace(temporary, path)
    except OSError as error:
        try:
            temporary.unlink()
        except OSError:
            pass
        raise QueueError(f"cannot write {path}: {error}") from error


def write_queue(path: Path, queue: dict) -> None:
    _write_atomic(path, json.dumps(queue, ensure_ascii=False, indent=2) + "\n")
    _write_atomic(path.with_suffix(".md"), render_markdown(queue))


def item_id(module: str, address: str) -> str:
    return f"{module}:{address}"


def collect_items(
    reports_dir: Path, modules: Iterable[str], matching: bool = False
) -> list[dict]:
    """Collect below-100 function rows from the canonical ``--nolib`` reports."""
    items: list[dict] = []
    for module in modules:
        path = reports_dir / f"{module}.json"
        if not path.exists():
            continue
        try:
            ledger = regress.parse_report(path)
        except regress.ConfigError as error:
            raise QueueError(str(error)) from error
        for address, row in ledger["rows"].items():
            if not regress.is_function(row):
                continue
            if row["matching"] >= 1.0:
                continue
            if not matching and row["effective"]:
                continue
            items.append(
                {
                    "id": item_id(module, address),
                    "module": module,
                    "address": address,
                    "name": row["name"],
                    "matching": row["matching"],
                    "effective": row["effective"],
                    "taken": False,
                    "done": False,
                }
            )
    items.sort(
        key=lambda item: (
            -item["matching"],
            item["module"].lower(),
            item["name"].lower(),
            item["address"],
        )
    )
    return items


def refresh(
    reports_dir: Path,
    queue_path: Path,
    modules: Iterable[str],
    matching: bool = False,
) -> dict:
    """Rebuild the queue from reports, preserving ``taken`` for survivors."""
    previous = load_queue(queue_path)
    flags_by_id = {
        item["id"]: (
            bool(item.get("taken", False)),
            bool(item.get("done", False)),
        )
        for item in previous["items"]
    }
    items = collect_items(reports_dir, modules, matching=matching)
    for item in items:
        taken, done = flags_by_id.get(item["id"], (False, False))
        item["taken"] = taken
        item["done"] = done
    queue = {
        "version": QUEUE_VERSION,
        "metric": "matching" if matching else DEFAULT_METRIC,
        "items": items,
    }
    write_queue(queue_path, queue)
    return queue


def next_item(queue: dict) -> dict | None:
    """Return the highest-ranked item from a module with no active work.

    A module has active work while it has an item with ``taken: true`` and
    ``done: false``; other modules are preferred so parallel sessions do not
    edit the same target at once.  Done items never block their module.
    """
    busy_modules = {
        item["module"]
        for item in queue["items"]
        if item.get("taken", False) and not item.get("done", False)
    }
    for item in queue["items"]:
        if item.get("taken", False) or item.get("done", False):
            continue
        if item["module"] in busy_modules:
            continue
        return item
    return None


def mark(queue_path: Path, target_id: str, taken: bool = True) -> dict:
    """Set the ``taken`` flag of one queue item and save the queue."""
    queue = load_queue(queue_path)
    for item in queue["items"]:
        if item["id"] == target_id:
            item["taken"] = bool(taken)
            write_queue(queue_path, queue)
            return item
    raise QueueError(f"no queue item with id {target_id!r}")


def take_next(queue_path: Path, claims: dict[str, float] | None = None) -> dict:
    """Mark the first untaken item as taken and return it."""
    queue = load_queue(queue_path)
    if claims:
        for item in queue["items"]:
            if item["id"] in claims and not item.get("done", False):
                item["taken"] = True
    item = next_item(queue)
    if item is None:
        raise QueueError("no untaken method in the queue")
    item["taken"] = True
    write_queue(queue_path, queue)
    return item


def mark_done(queue_path: Path, target_id: str) -> dict:
    """Mark a method's work complete while it remains below 100%."""
    queue = load_queue(queue_path)
    for item in queue["items"]:
        if item["id"] == target_id:
            item["taken"] = True
            item["done"] = True
            write_queue(queue_path, queue)
            return item
    raise QueueError(f"no queue item with id {target_id!r}")


def format_item(item: dict) -> str:
    return f"{item['id']}  {100.0 * item['matching']:.2f}%  {item['name']}"


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    subparsers = parser.add_subparsers(dest="command", required=True)

    refresh_parser = subparsers.add_parser("refresh")
    refresh_parser.add_argument("--matching", action="store_true")
    refresh_parser.add_argument("--reports", type=Path, default=None)
    refresh_parser.add_argument("--queue", type=Path, default=None)

    for name in ("next", "take-next"):
        command = subparsers.add_parser(name)
        command.add_argument("--queue", type=Path, default=None)

    mark_parser = subparsers.add_parser("mark")
    mark_parser.add_argument("item_id")
    mark_parser.add_argument("--untaken", action="store_true")
    mark_parser.add_argument("--queue", type=Path, default=None)

    done_parser = subparsers.add_parser("done")
    done_parser.add_argument("item_id")
    done_parser.add_argument("--queue", type=Path, default=None)
    return parser


CLAIM_TTL_SECONDS = 4 * 60 * 60


def queue_state_path(queue_path: Path, suffix: str) -> Path:
    digest = hashlib.sha1(str(queue_path.resolve()).encode("utf-8")).hexdigest()[:16]
    return Path(tempfile.gettempdir()) / f"sd1-method-queue-{digest}{suffix}"


def load_claims(queue_path: Path) -> dict[str, float]:
    path = queue_state_path(queue_path, ".claims")
    try:
        document = json.loads(path.read_text(encoding="utf-8"))
    except (FileNotFoundError, OSError, ValueError):
        return {}
    if not isinstance(document, dict):
        return {}
    now = time.time()
    claims: dict[str, float] = {}
    for key, value in document.items():
        if (
            isinstance(key, str)
            and isinstance(value, (int, float))
            and now - value < CLAIM_TTL_SECONDS
        ):
            claims[key] = float(value)
    return claims


def save_claims(queue_path: Path, claims: dict[str, float]) -> None:
    path = queue_state_path(queue_path, ".claims")
    temporary = path.with_name(path.name + ".tmp")
    try:
        temporary.write_text(
            json.dumps(claims, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
        )
        os.replace(temporary, path)
    except OSError:
        try:
            temporary.unlink()
        except OSError:
            pass


@contextlib.contextmanager
def queue_lock(queue_path: Path, timeout: float = 60.0):
    """Serialize queue read-modify-write operations across parallel sessions."""
    lock_path = queue_state_path(queue_path, ".lock")
    handle = open(lock_path, "a+b")
    try:
        if handle.tell() == 0:
            handle.write(b"\0")
            handle.flush()
        if os.name == "nt":
            import msvcrt

            deadline = time.monotonic() + timeout
            while True:
                try:
                    handle.seek(0)
                    msvcrt.locking(handle.fileno(), msvcrt.LK_NBLCK, 1)
                    break
                except OSError:
                    if time.monotonic() >= deadline:
                        raise QueueError(f"timed out waiting for queue lock {lock_path}")
                    time.sleep(0.05)
        else:
            import fcntl

            fcntl.flock(handle.fileno(), fcntl.LOCK_EX)
        yield
    finally:
        try:
            if os.name == "nt":
                import msvcrt

                handle.seek(0)
                msvcrt.locking(handle.fileno(), msvcrt.LK_UNLCK, 1)
            else:
                import fcntl

                fcntl.flock(handle.fileno(), fcntl.LOCK_UN)
        finally:
            handle.close()


def main(argv: list[str] | None = None, root: Path | None = None) -> int:
    args = build_parser().parse_args(argv)
    base = Path(root) if root is not None else ROOT
    queue_path = args.queue or (base / "reports" / "method-queue.json")
    try:
        with queue_lock(queue_path):
            if args.command == "refresh":
                previous = load_queue(queue_path)
                claims = load_claims(queue_path)
                now = time.time()
                for previous_item in previous.get("items", []):
                    if previous_item.get("taken") and not previous_item.get("done"):
                        claims.setdefault(previous_item["id"], now)
                reports_dir = args.reports or (base / "reports" / "reccmp")
                queue = refresh(
                    reports_dir,
                    queue_path,
                    canonical_modules(base),
                    matching=args.matching,
                )
                for item in queue["items"]:
                    if item["id"] in claims:
                        if item.get("done"):
                            claims.pop(item["id"], None)
                        else:
                            item["taken"] = True
                write_queue(queue_path, queue)
                save_claims(queue_path, claims)
                print(
                    f"{len(queue['items'])} methods below 100 "
                    f"({queue['metric']}) -> {queue_path}"
                )
            elif args.command == "next":
                queue = load_queue(queue_path)
                claims = load_claims(queue_path)
                for item in queue["items"]:
                    if item["id"] in claims and not item.get("done", False):
                        item["taken"] = True
                item = next_item(queue)
                if item is None:
                    print("no untaken method in the queue")
                    return 1
                print(format_item(item))
            elif args.command == "take-next":
                claims = load_claims(queue_path)
                item = take_next(queue_path, claims)
                claims[item["id"]] = time.time()
                save_claims(queue_path, claims)
                print(format_item(item))
            elif args.command == "mark":
                item = mark(queue_path, args.item_id, taken=not args.untaken)
                claims = load_claims(queue_path)
                if item["taken"]:
                    claims[item["id"]] = time.time()
                else:
                    claims.pop(item["id"], None)
                save_claims(queue_path, claims)
                print(f"{item['id']} taken={str(item['taken']).lower()}")
            elif args.command == "done":
                item = mark_done(queue_path, args.item_id)
                claims = load_claims(queue_path)
                claims.pop(item["id"], None)
                save_claims(queue_path, claims)
                print(f"{item['id']} done={str(item['done']).lower()}")
    except QueueError as error:
        print(f"method_queue: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
