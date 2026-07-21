#!/usr/bin/env python3
"""Compile and run every solution in bank/. A solution is not done until this passes.

    python3 tools/verify.py                # everything, cached
    python3 tools/verify.py two-sum lru-cache
    python3 tools/verify.py --no-cache --json
"""
import argparse, concurrent.futures as cf, hashlib, json, os, shutil, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BANK = os.path.join(ROOT, "bank")
CACHE_DIR = os.path.join(ROOT, ".verify-cache")
CACHE_FILE = os.path.join(CACHE_DIR, "results.json")
PCH_DIR = os.path.join(CACHE_DIR, "pch")
CXXFLAGS = ["-std=c++20", "-O1", "-Wno-unused-result"]
TIMEOUT_COMPILE, TIMEOUT_RUN = 120, 20
HAS_JAVAC = shutil.which("javac") is not None


def build_pch():
    """Precompiled <bits/stdc++.h>. Cuts per-file compile from ~1.5s to ~0.3s."""
    gch = os.path.join(PCH_DIR, "bits", "stdc++.h.gch")
    if os.path.exists(gch):
        return True
    os.makedirs(os.path.join(PCH_DIR, "bits"), exist_ok=True)
    hdr = os.path.join(PCH_DIR, "bits", "stdc++.h")
    with open(hdr, "w") as f:
        f.write("#include_next <bits/stdc++.h>\n")
    r = subprocess.run(["g++", *CXXFLAGS, "-x", "c++-header", hdr, "-o", gch],
                       capture_output=True, timeout=300)
    if r.returncode != 0:
        shutil.rmtree(PCH_DIR, ignore_errors=True)
        return False
    return True


def _run(cmd, cwd=None, timeout=TIMEOUT_RUN, env=None):
    try:
        r = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True, timeout=timeout, env=env)
        return r.returncode, (r.stdout or "") + (r.stderr or "")
    except subprocess.TimeoutExpired:
        return 124, f"TIMEOUT after {timeout}s"
    except Exception as e:
        return 125, f"{type(e).__name__}: {e}"


def verify_cpp(path, tmp, use_pch):
    exe = os.path.join(tmp, "a.out")
    cmd = ["g++", *CXXFLAGS]
    if use_pch:
        cmd += ["-I", PCH_DIR]
    cmd += [path, "-o", exe]
    rc, out = _run(cmd, timeout=TIMEOUT_COMPILE)
    if rc != 0:
        return False, "COMPILE FAILED\n" + out[-3000:]
    rc, out = _run([exe])
    if rc != 0:
        return False, f"RUNTIME FAILED (exit {rc})\n" + out[-3000:]
    return True, out.strip()[-400:]


def verify_py(path, tmp):
    rc, out = _run([sys.executable, path])
    if rc != 0:
        return False, f"FAILED (exit {rc})\n" + out[-3000:]
    return True, out.strip()[-400:]


def verify_java(path, tmp):
    if not HAS_JAVAC:
        return None, "javac not installed, skipped"
    rc, out = _run(["javac", "-d", tmp, path], timeout=TIMEOUT_COMPILE)
    if rc != 0:
        return False, "COMPILE FAILED\n" + out[-3000:]
    rc, out = _run(["java", "-ea", "-cp", tmp, "Solution"])
    if rc != 0:
        return False, f"RUNTIME FAILED (exit {rc})\n" + out[-3000:]
    return True, out.strip()[-400:]


SQL_SPLIT = "-- ===== TEST"


def strip_sql_comments(text):
    out = []
    for line in text.splitlines():
        s = line.strip()
        if s.startswith("--") or not s:
            continue
        out.append(line)
    return "\n".join(out)


def verify_sql(path, tmp):
    """Run the query against SQLite over the fixture in test.sql, diff against expected.txt.

    LeetCode runs MySQL. SQLite 3.46 takes most of what these problems need (CTEs, window
    functions, IFNULL). A query using MySQL-only syntax marks itself `-- verify: manual` and
    explains in a comment how it was checked instead.
    """
    d = os.path.dirname(path)
    src = open(path).read()
    if "-- verify: manual" in src:
        return None, "MySQL-only syntax, marked manual"
    fixture, expected = os.path.join(d, "test.sql"), os.path.join(d, "expected.txt")
    for f in (fixture, expected):
        if not os.path.exists(f):
            return False, f"missing {os.path.basename(f)} (SQL problems need both)"

    import sqlite3
    exp_lines = [l.rstrip("\n") for l in open(expected).read().strip().splitlines()]
    ordered = False
    if exp_lines and exp_lines[0].strip().lower() in ("#ordered", "#unordered"):
        ordered = exp_lines.pop(0).strip().lower() == "#ordered"
    if exp_lines and not exp_lines[0].startswith("|"):
        exp_lines = exp_lines[1:]                       # drop the column-name header
    want = [l.strip().strip("|") for l in exp_lines if l.strip()]

    # DELETE/UPDATE problems produce no rows, so an empty expected.txt would pass no matter what the
    # statement did. Those ship a post.sql that reads the table back, and we diff that instead.
    post = os.path.join(d, "post.sql")
    try:
        con = sqlite3.connect(":memory:")
        con.executescript(open(fixture).read())
        query = strip_sql_comments(src)
        if os.path.exists(post):
            con.executescript(query)                    # may be several statements
            rows = con.execute(strip_sql_comments(open(post).read())).fetchall()
        else:
            rows = con.execute(query).fetchall()
    except Exception as e:
        return False, f"SQL FAILED: {type(e).__name__}: {e}"
    got = ["|".join("NULL" if v is None else str(v) for v in r) for r in rows]
    a, b = (got, want) if ordered else (sorted(got), sorted(want))
    if a != b:
        return False, ("ROWS DIFFER\n  got:  " + "\n        ".join(got[:12])
                       + "\n  want: " + "\n        ".join(want[:12]))
    return True, f"{len(rows)} rows, {'ordered' if ordered else 'unordered'}"


def verify_js(path, tmp):
    """LeetCode's JS-only problems (LC 2619-2726). Runs under node; asserts go at the bottom."""
    if not shutil.which("node"):
        return None, "node not installed, skipped"
    rc, out = _run(["node", path])
    if rc != 0:
        return False, f"FAILED (exit {rc})\n" + out[-3000:]
    return True, out.strip()[-400:]


def verify_sh(path, tmp):
    """Shell problems: test.sh sets up its fixture, runs solution.sh, and exits non-zero on mismatch."""
    d = os.path.dirname(path)
    t = os.path.join(d, "test.sh")
    if not os.path.exists(t):
        return False, "missing test.sh"
    rc, out = _run(["bash", t], cwd=d)
    if rc != 0:
        return False, f"FAILED (exit {rc})\n" + out[-3000:]
    return True, out.strip()[-400:]


def verify_problem(slug, use_pch):
    d = os.path.join(BANK, slug)
    res = {"slug": slug, "langs": {}, "ok": True, "empty": True}
    with tempfile.TemporaryDirectory(prefix=f"lcv-{slug}-") as tmp:
        for fname, fn in (("solution.cpp", lambda p, t: verify_cpp(p, t, use_pch)),
                          ("solution.py", verify_py),
                          ("Solution.java", verify_java),
                          ("solution.sql", verify_sql),
                          ("solution.js", verify_js),
                          ("solution.sh", verify_sh)):
            p = os.path.join(d, fname)
            if not os.path.exists(p):
                continue
            res["empty"] = False
            ok, msg = fn(p, tmp)
            res["langs"][fname] = {"ok": ok, "msg": msg}
            if ok is False:
                res["ok"] = False
    if res["empty"]:
        res["ok"] = False
        res["langs"]["<none>"] = {"ok": False, "msg": "no solution files"}
    return res


def fingerprint(slug):
    d = os.path.join(BANK, slug)
    h = hashlib.sha256()
    for f in sorted(os.listdir(d)):
        if f.endswith((".cpp", ".py", ".java", ".sql", ".sh", ".txt")):
            h.update(f.encode())
            with open(os.path.join(d, f), "rb") as fh:
                h.update(fh.read())
    return h.hexdigest()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("slugs", nargs="*")
    ap.add_argument("--no-cache", action="store_true")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("-j", type=int, default=min(8, (os.cpu_count() or 4)))
    ap.add_argument("-q", "--quiet-pass", action="store_true", help="only print failures")
    a = ap.parse_args()

    os.makedirs(CACHE_DIR, exist_ok=True)
    use_pch = build_pch()
    slugs = a.slugs or sorted(s for s in os.listdir(BANK)
                              if os.path.isdir(os.path.join(BANK, s)))
    if not slugs:
        print("bank/ is empty")
        return 0

    cache = {}
    if os.path.exists(CACHE_FILE) and not a.no_cache:
        try:
            cache = json.load(open(CACHE_FILE))
        except Exception:
            cache = {}

    todo, results = [], {}
    for s in slugs:
        fp = fingerprint(s)
        hit = cache.get(s)
        if hit and hit.get("fp") == fp and hit.get("ok") and not a.no_cache:
            results[s] = {**hit["res"], "cached": True}
        else:
            todo.append((s, fp))

    with cf.ThreadPoolExecutor(max_workers=a.j) as ex:
        futs = {ex.submit(verify_problem, s, use_pch): (s, fp) for s, fp in todo}
        for fut in cf.as_completed(futs):
            s, fp = futs[fut]
            r = fut.result()
            results[s] = r
            cache[s] = {"fp": fp, "ok": r["ok"], "res": r}

    json.dump(cache, open(CACHE_FILE, "w"))

    if a.json:
        print(json.dumps(results, indent=1))
    else:
        for s in slugs:
            r = results[s]
            tag = "PASS" if r["ok"] else "FAIL"
            if r["ok"] and (a.quiet_pass or r.get("cached")):
                continue
            langs = ",".join(k.split(".")[-1] for k, v in r["langs"].items() if v["ok"])
            print(f"[{tag}] {s} ({langs or 'none'})")
            if not r["ok"]:
                for k, v in r["langs"].items():
                    if v["ok"] is False:
                        print(f"    {k}: {v['msg']}")
    n_ok = sum(1 for r in results.values() if r["ok"])
    print(f"\n{n_ok}/{len(slugs)} passed"
          + (f"  ({len(slugs) - n_ok} FAILING)" if n_ok != len(slugs) else "")
          + ("" if HAS_JAVAC else "  [javac missing: java skipped]"))
    return 0 if n_ok == len(slugs) else 1


if __name__ == "__main__":
    sys.exit(main())
