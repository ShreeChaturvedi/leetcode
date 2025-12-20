#!/usr/bin/env python3
"""Hand out the next unsolved problems without ever handing the same one to two agents.

    python3 tools/next_work.py 8            # claim the next 8 and print them
    python3 tools/next_work.py 8 --peek     # look without claiming
    python3 tools/next_work.py --release <slug>...   # put slugs back (agent died)
    python3 tools/next_work.py --status

A problem counts as unavailable if it is done, already has solution files on disk, or sits in the
claim ledger at scratch/assigned.json. The ledger is the piece a plain "what is still todo" query
misses: an agent that has been running two minutes has claimed its batch but written nothing yet.

Priority: summed company frequency, then difficulty, so the problems companies actually ask land first.
"""
import argparse, json, os, sys, time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BANK = os.path.join(ROOT, "bank")
LEDGER = os.path.join(ROOT, "scratch", "assigned.json")
ORDER = {"Easy": 0, "Medium": 1, "Hard": 2, "Unknown": 3}
STALE_HOURS = 3


def load_ledger():
    if not os.path.exists(LEDGER):
        return {}
    try:
        return json.load(open(LEDGER))
    except Exception:
        return {}


def save_ledger(d):
    os.makedirs(os.path.dirname(LEDGER), exist_ok=True)
    json.dump(d, open(LEDGER, "w"), indent=1)


def state():
    out = {}
    for s in sorted(os.listdir(BANK)):
        p = os.path.join(BANK, s, "meta.json")
        if not os.path.exists(p):
            continue
        m = json.load(open(p))
        m["_files"] = [f for f in os.listdir(os.path.join(BANK, s))
                       if f.startswith(("solution", "Solution"))]
        out[s] = m
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("n", nargs="?", type=int, default=8)
    ap.add_argument("--peek", action="store_true")
    ap.add_argument("--release", nargs="+", metavar="SLUG")
    ap.add_argument("--status", action="store_true")
    ap.add_argument("--label", default="", help="who is taking this batch, for the ledger")
    a = ap.parse_args()

    probs, ledger = state(), load_ledger()

    # A claim older than STALE_HOURS belonged to an agent that died. Reclaim it.
    now = time.time()
    for slug in [k for k, v in ledger.items()
                 if now - v.get("at", 0) > STALE_HOURS * 3600 or probs.get(k, {}).get("status") == "done"]:
        ledger.pop(slug)

    if a.release:
        for s in a.release:
            ledger.pop(s, None)
        save_ledger(ledger)
        print(f"released {len(a.release)}")
        return 0

    done = sum(1 for m in probs.values() if m["status"] == "done")
    if a.status:
        held = {k: v for k, v in ledger.items() if probs.get(k, {}).get("status") != "done"}
        print(f"done {done}/{len(probs)}   claimed and open {len(held)}")
        for s, v in sorted(held.items(), key=lambda kv: kv[1].get("at", 0)):
            age = int((now - v.get("at", 0)) / 60)
            print(f"  {s:55s} {v.get('label','?'):22s} {age}m")
        return 0

    avail = [(-sum(x or 0 for x in m["companies"].values()), ORDER[m["difficulty"]], s)
             for s, m in probs.items()
             if m["status"] != "done" and not m["_files"] and s not in ledger]
    avail.sort()
    picked = [s for _, _, s in avail[:a.n]]

    if not a.peek:
        for s in picked:
            ledger[s] = {"at": now, "label": a.label or "unlabelled"}
        save_ledger(ledger)

    print(" ".join(picked))
    print(f"\n# {len(picked)} claimed, {len(avail) - len(picked)} still unclaimed, "
          f"{done}/{len(probs)} done", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())
