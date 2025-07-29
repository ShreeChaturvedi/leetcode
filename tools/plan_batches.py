#!/usr/bin/env python3
"""Assign every unsolved problem to a batch so parallel agents never collide.

Priority: Blind 75 first, then company problems by summed reported frequency, then difficulty.
Related problems (same pattern / adjacent ids) land in the same batch so one agent sees the family.

    python3 tools/plan_batches.py --size 10          # write scratch/batches.json
    python3 tools/plan_batches.py --show 3           # print batch 3's slugs
    python3 tools/plan_batches.py --status           # per-batch done counts
"""
import argparse, json, os, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BANK = os.path.join(ROOT, "bank")
OUT = os.path.join(ROOT, "scratch", "batches.json")
ORDER = {"Easy": 0, "Medium": 1, "Hard": 2, "Unknown": 3}


def load():
    out = []
    for s in sorted(os.listdir(BANK)):
        p = os.path.join(BANK, s, "meta.json")
        if os.path.exists(p):
            out.append(json.load(open(p)))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--size", type=int, default=10)
    ap.add_argument("--show", type=int)
    ap.add_argument("--status", action="store_true")
    ap.add_argument("--field", default="status", choices=["status", "notes_status"])
    a = ap.parse_args()

    probs = load()
    by_slug = {m["slug"]: m for m in probs}

    if a.show is not None or a.status:
        batches = json.load(open(OUT))["batches"]
        if a.show is not None:
            b = next(x for x in batches if x["id"] == a.show)
            print("\n".join(b["slugs"]))
            return 0
        for b in batches:
            done = sum(1 for s in b["slugs"] if by_slug[s][a.field] == "done")
            flag = "" if done == len(b["slugs"]) else "  <-- open"
            print(f"batch {b['id']:>3}  {done}/{len(b['slugs']):<3} {b['label']}{flag}")
        return 0

    def freq(m):
        return sum(v or 0 for v in m["companies"].values())

    def key(m):
        return (0 if "blind75" in m["lists"] else 1,
                m.get("pattern") or "zzz" if "blind75" in m["lists"] else "",
                -freq(m), ORDER[m["difficulty"]], m["id"] or 0)

    ordered = sorted(probs, key=key)
    batches = []
    for i in range(0, len(ordered), a.size):
        chunk = ordered[i:i + a.size]
        b75 = sum(1 for m in chunk if "blind75" in m["lists"])
        label = (f"blind75/{chunk[0].get('pattern')}" if b75 == len(chunk)
                 else f"companies ({chunk[0]['difficulty']}..{chunk[-1]['difficulty']})")
        batches.append({"id": len(batches) + 1, "label": label,
                        "slugs": [m["slug"] for m in chunk]})
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    json.dump({"size": a.size, "count": len(batches), "batches": batches}, open(OUT, "w"), indent=1)
    print(f"{len(batches)} batches of <= {a.size} over {len(ordered)} problems -> {OUT}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
