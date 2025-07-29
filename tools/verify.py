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


def verify_problem(slug, use_pch):
    d = os.path.join(BANK, slug)
    res = {"slug": slug, "langs": {}, "ok": True, "empty": True}
    with tempfile.TemporaryDirectory(prefix=f"lcv-{slug}-") as tmp:
        for fname, fn in (("solution.cpp", lambda p, t: verify_cpp(p, t, use_pch)),
                          ("solution.py", verify_py),
                          ("Solution.java", verify_java)):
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
        if f.endswith((".cpp", ".py", ".java")):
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
