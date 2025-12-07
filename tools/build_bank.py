#!/usr/bin/env python3
"""Build bank/<slug>/meta.json for the union of every source list. Idempotent.

Sources:
  scratch/lc_all.json          LeetCode public catalog (slug -> id, title, difficulty)
  lists/blind75.json           neetcode blind 75
  lists/company/<C>.json       scraped Premium company lists
Writes bank/<slug>/meta.json and lists/index.json (the master roster).
Never clobbers solver-owned fields (status, approaches, langs, notes_status).
"""
import json, os, re, sys, urllib.request

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BANK = os.path.join(ROOT, "bank")
CATALOG = os.path.join(ROOT, "scratch", "lc_all.json")
OWNED = ("status", "approaches", "langs", "notes_status", "solved_by", "review")
DIFF = {1: "Easy", 2: "Medium", 3: "Hard"}


def catalog():
    if not os.path.exists(CATALOG):
        os.makedirs(os.path.dirname(CATALOG), exist_ok=True)
        req = urllib.request.Request("https://leetcode.com/api/problems/all/",
                                     headers={"User-Agent": "Mozilla/5.0"})
        with urllib.request.urlopen(req, timeout=60) as r, open(CATALOG, "wb") as f:
            f.write(r.read())
    d = json.load(open(CATALOG))
    out = {}
    for p in d["stat_status_pairs"]:
        s = p["stat"]
        out[s["question__title_slug"]] = {
            "id": s["frontend_question_id"],
            "title": s["question__title"],
            "difficulty": DIFF.get(p["difficulty"]["level"], "Unknown"),
            "paid_only": p["paid_only"],
        }
    return out


def slugify(t):
    return re.sub(r"-+", "-", re.sub(r"[^a-z0-9]+", "-", t.lower())).strip("-")


def load_sources():
    """-> {slug: {"lists": set, "companies": {name: freq}, "title": str, "topics": [...]}}"""
    acc = {}

    def touch(slug, title=None, topics=None):
        e = acc.setdefault(slug, {"lists": set(), "companies": {}, "title": title, "topics": []})
        if title and not e["title"]:
            e["title"] = title
        if topics and not e["topics"]:
            e["topics"] = topics
        return e

    p = os.path.join(ROOT, "lists", "blind75.json")
    if os.path.exists(p):
        for pattern, items in json.load(open(p)).items():
            for it in items:
                slug = (it.get("link") or "").strip("/") or slugify(it["problem"])
                e = touch(slug, it["problem"])
                e["lists"].add("blind75")
                e.setdefault("pattern", pattern)
                e["pattern"] = pattern

    cdir = os.path.join(ROOT, "lists", "company")
    for fn in sorted(os.listdir(cdir)) if os.path.isdir(cdir) else []:
        if not fn.endswith(".json"):
            continue
        d = json.load(open(os.path.join(cdir, fn)))
        comp = d.get("company") or fn[:-5]
        for q in d.get("problems", []):
            slug = q.get("slug") or slugify(q.get("title", ""))
            if not slug:
                continue
            e = touch(slug, q.get("title"), q.get("topics"))
            # The scraped id comes from the live GraphQL API. scratch/lc_all.json is a snapshot and
            # goes stale on recent problems, so the live value wins when the two disagree.
            if q.get("id"):
                try:
                    e["live_id"] = int(q["id"])
                except (TypeError, ValueError):
                    pass
            e["companies"][comp] = q.get("frequency")
            e["lists"].add(f"company:{comp}")
    return acc


def main():
    cat = catalog()
    src = load_sources()
    os.makedirs(BANK, exist_ok=True)
    unknown, roster = [], []

    for slug, e in sorted(src.items()):
        c = cat.get(slug)
        if not c:
            unknown.append(slug)
        d = os.path.join(BANK, slug)
        os.makedirs(d, exist_ok=True)
        mp = os.path.join(d, "meta.json")
        prev = json.load(open(mp)) if os.path.exists(mp) else {}
        meta = {
            "slug": slug,
            "id": e.get("live_id") or (c or {}).get("id"),
            "title": (c or {}).get("title") or e["title"] or slug,
            "difficulty": (c or {}).get("difficulty", "Unknown"),
            "paid_only": (c or {}).get("paid_only", False),
            "url": f"https://leetcode.com/problems/{slug}/",
            "topics": e["topics"],
            "pattern": e.get("pattern"),
            "lists": sorted(e["lists"]),
            "companies": {k: v for k, v in sorted(e["companies"].items())},
            "status": "todo",
            "approaches": [],
            "langs": [],
            "notes_status": "todo",
        }
        for k in OWNED:
            if k in prev:
                meta[k] = prev[k]
        with open(mp, "w") as f:
            json.dump(meta, f, indent=1)
            f.write("\n")   # agents edit these by hand; a trailing newline keeps diffs clean
        roster.append({k: meta[k] for k in
                       ("slug", "id", "title", "difficulty", "lists", "status", "notes_status")})

    json.dump({"count": len(roster), "problems": roster},
              open(os.path.join(ROOT, "lists", "index.json"), "w"), indent=1)
    print(f"bank: {len(roster)} problems")
    if unknown:
        print(f"WARNING {len(unknown)} slugs not in the LeetCode catalog "
              f"(id/difficulty unknown): {', '.join(unknown[:15])}"
              + (" ..." if len(unknown) > 15 else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main())
