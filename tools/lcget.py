#!/usr/bin/env python3
"""Fetch a problem's real statement, constraints, and C++ signature. Do not solve from memory.

    python3 tools/lcget.py two-sum
    python3 tools/lcget.py two-sum --full      # examples and hints too

leetcode.com/problems/<slug>/ is a JavaScript shell, so WebFetch on it returns nothing useful. This
hits the same GraphQL endpoint the page does. Public problems need no auth. Premium problems need a
session cookie in scratch/leetcode_cookies.json (see tools/grab_cookies.py); without one they come
back with null content and this says so instead of guessing.

Responses cache in scratch/problems/<slug>.json.
"""
import argparse, html, json, os, re, sys, urllib.request

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CACHE = os.path.join(ROOT, "scratch", "problems")
COOKIES = os.path.join(ROOT, "scratch", "leetcode_cookies.json")
Q = """query q($titleSlug:String!){question(titleSlug:$titleSlug){
questionFrontendId title titleSlug difficulty isPaidOnly content topicTags{name}
codeSnippets{lang code} exampleTestcases hints sampleTestCase}}"""


def detag(s):
    """Strip tags BEFORE unescaping. The other order eats '1 <= n <= 20' as if it were a tag."""
    if not s:
        return ""
    s = re.sub(r"<sup>", "^", s)
    s = re.sub(r"<[^>]+>", "", s)
    s = html.unescape(s)
    return re.sub(r"\n{3,}", "\n\n", s).strip()


def fetch(slug):
    os.makedirs(CACHE, exist_ok=True)
    cp = os.path.join(CACHE, f"{slug}.json")
    if os.path.exists(cp):
        d = json.load(open(cp))
        if d.get("content"):
            return d
    hdr = {"Content-Type": "application/json", "Referer": f"https://leetcode.com/problems/{slug}/",
           "User-Agent": "Mozilla/5.0 (X11; Linux x86_64) AppleWebKit/537.36 Chrome/146.0.0.0"}
    if os.path.exists(COOKIES):
        c = json.load(open(COOKIES))
        hdr["Cookie"] = "; ".join(f"{k}={v}" for k, v in c.items())
        if "csrftoken" in c:
            hdr["x-csrftoken"] = c["csrftoken"]
    body = json.dumps({"query": Q, "variables": {"titleSlug": slug}}).encode()
    req = urllib.request.Request("https://leetcode.com/graphql/", data=body, headers=hdr)
    with urllib.request.urlopen(req, timeout=45) as r:
        d = json.loads(r.read())
    q = (d.get("data") or {}).get("question")
    if not q:
        raise SystemExit(f"lcget: no such problem '{slug}' (errors: {d.get('errors')})")
    json.dump(q, open(cp, "w"))
    return q


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("slug")
    ap.add_argument("--full", action="store_true", help="examples, hints, all code snippets")
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args()

    q = fetch(a.slug)
    if a.json:
        print(json.dumps(q, indent=1))
        return 0

    print(f"LC {q['questionFrontendId']} | {q['title']} | {q['difficulty']}"
          + (" | PREMIUM" if q["isPaidOnly"] else ""))
    print("topics: " + ", ".join(t["name"] for t in q.get("topicTags") or []) or "none")
    text = detag(q.get("content"))
    if not text:
        print("\nCONTENT UNAVAILABLE (premium and no session cookie). Do not guess the statement.\n"
              "Reconstruct from a mirror (doocs/leetcode, leetcode.ca, neetcode) and say so in the\n"
              "file header, naming the source and the signature you assumed.")
    else:
        if a.full:
            print("\n" + text)
        else:                                   # constraints are what people get wrong
            i = text.lower().rfind("constraints")
            print("\n" + (text[i:] if i >= 0 else text[-900:]))
    cpp = [s["code"] for s in q.get("codeSnippets") or [] if s["lang"] == "C++"]
    if cpp:
        print("\n--- exact C++ signature ---\n" + cpp[0])
    if a.full:
        for lang in ("Python3", "Java", "JavaScript", "MySQL"):
            for s in q.get("codeSnippets") or []:
                if s["lang"] == lang:
                    print(f"\n--- {lang} ---\n{s['code']}")
        if q.get("hints"):
            print("\n--- hints ---")
            for h in q["hints"]:
                print("- " + detag(h))
    return 0


if __name__ == "__main__":
    sys.exit(main())
