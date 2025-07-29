#!/usr/bin/env python3
"""Assemble web/index.html from shell + fragments (contract v2). Deterministic, no deps.

Usage: python3 build.py
Output: web/index.html, a plain local file. Open it directly in a browser.
Exits nonzero on contract violations.
"""
import json, re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
REPO = ROOT.parent
DIFF = {"Easy": "d-e", "Medium": "d-m", "Hard": "d-h"}

def die(msg):
    print(f"build.py: ERROR: {msg}", file=sys.stderr)
    sys.exit(1)

def main():
    shell = (ROOT / "shell" / "shell.html").read_text()
    data = json.loads((REPO / "blind75.json").read_text())

    frags = sorted([d for d in (ROOT / "fragments").iterdir() if d.is_dir()],
                   key=lambda d: d.name) if (ROOT / "fragments").is_dir() else []
    built = {}
    sections, anims = [], []
    for d in frags:
        m = re.match(r"^(\d{2})-", d.name)
        if not m:
            die(f"fragment dir {d.name} lacks NN- prefix")
        num = m.group(1)
        c, a = d / "content.html", d / "anim.js"
        if not c.is_file():
            die(f"{d.name}: missing content.html")
        html = c.read_text()
        if html.count('<section class="problem"') != 1:
            die(f"{d.name}: content.html must contain exactly one .problem section")
        if f'id="p{num}"' not in html:
            die(f'{d.name}: section id must be "p{num}"')
        if re.search(r"<(script|style|table)\b", html, re.I):
            die(f"{d.name}: script/style/table tags are forbidden in fragments")
        if 'class="tabs"' in html or 'class="tab ' in html or 'class="panel' in html:
            die(f"{d.name}: legacy v1 tab markup, migrate to segbar/approach")
        if 'class="brief"' not in html:
            die(f"{d.name}: missing .brief")
        if "—" in html:
            die(f"{d.name}: em dash found in content")
        js = a.read_text() if a.is_file() else ""
        refs = set(re.findall(r'data-anim="([^"]+)"', html))
        regs = set(re.findall(r"registerAnim\(\s*['\"]([^'\"]+)['\"]", js))
        if refs - regs:
            die(f"{d.name}: data-anim without registerAnim: {sorted(refs - regs)}")
        bad = re.findall(r"\b(u?int(?:8|16|32|64)_t|\bu8\b|\bu16\b|\bu32\b|\bu64\b)", html + js)
        if bad:
            die(f"{d.name}: fixed-width integer types found: {sorted(set(bad))}")
        ns = len(re.findall(r'class="seg[ "]', html))
        na = len(re.findall(r'class="approach[ "]', html))
        if ns != na:
            die(f"{d.name}: {ns} segs vs {na} approaches")
        for brief in re.findall(r'<p class="brief">(.*?)</p>', html, re.S):
            plain = re.sub(r"<[^>]+>", "", brief)
            if len(plain) > 260:
                die(f"{d.name}: .brief over budget ({len(plain)} chars > 260)")
        built[num] = d
        sections.append(html.strip())
        if js.strip():
            anims.append(f"/* {d.name} */\n{js.strip()}")

    nav, n = [], 0
    for cat, probs in data.items():
        nav.append(f'<div class="navcat">{cat.replace("&", "&amp;")}</div>')
        for p in probs:
            n += 1
            num = f"{n:02d}"
            dclass = DIFF[p["difficulty"]]
            title = p["problem"].replace("&", "&amp;")
            inner = (f'<span class="nn">{num}</span><span class="nt">{title}</span>'
                     f'<span class="nd {dclass}">{p["difficulty"][0]}</span>')
            if num in built:
                nav.append(f'<div class="navrow is-built"><a href="#p{num}">{inner}</a>'
                           f'<button class="mark" data-p="{num}" type="button"></button></div>')
            else:
                nav.append(f'<div class="navrow is-stub"><span class="nrow">{inner}</span></div>')
    if n != 75:
        die(f"expected 75 problems in blind75.json, got {n}")

    out = (shell
           .replace("<!--NAV-->", "\n".join(nav))
           .replace("<!--SECTIONS-->", "\n\n".join(sections))
           .replace("/*ANIMS*/", "\n\n".join(anims) if anims else "/* no fragments yet */"))
    for marker in ("<!--NAV-->", "<!--SECTIONS-->", "/*ANIMS*/"):
        if marker in out:
            die(f"marker {marker} not replaced (shell template edited?)")

    # shell carries its own meta/title tags at the top. Hoist everything before <style> into head.
    head_part, _, rest = out.partition("<style>")
    page = ('<!doctype html>\n<html lang="en">\n<head>\n' + head_part.strip() +
            '\n</head>\n<body>\n<style>' + rest + '\n</body>\n</html>\n')
    (ROOT / "index.html").write_text(page)
    for stale in ("blind75-prep.html", "blind75-prep.local.html"):
        (ROOT / stale).unlink(missing_ok=True)
    kb = len(page.encode()) // 1024
    print(f"build.py: ok. {len(built)} problem(s) built {sorted(built)}, {kb} KB -> index.html")

if __name__ == "__main__":
    main()
