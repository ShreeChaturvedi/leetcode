#!/usr/bin/env python3
"""Regenerate docs/issues/001-remaining-problems.md from the live state of bank/.

    python3 tools/gen_backlog.py

The issue body is generated rather than hand-written so it cannot drift from meta.json. Rerun it
after any batch of solving and commit the result.
"""
import json, os, collections

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "docs", "issues", "001-remaining-problems.md")

rows = []
for s in sorted(os.listdir(os.path.join(ROOT, "bank"))):
    p = os.path.join(ROOT, "bank", s, "meta.json")
    if os.path.exists(p):
        rows.append(json.load(open(p)))

todo = [m for m in rows if m["status"] not in ("done", "broken")]
broken = [m for m in rows if m["status"] == "broken"]
done = sum(1 for m in rows if m["status"] == "done")   # broken counts as neither
todo.sort(key=lambda m: (-sum(v or 0 for v in m["companies"].values()), m["difficulty"], m["slug"]))
bydiff = collections.Counter(m["difficulty"] for m in todo)

body = [
    "---",
    'title: "Solve the remaining %d problems"' % len(todo),
    "labels: pass-1, solving",
    "---",
    "",
    "Pass 1 stands at **%d of %d solved and verified**. The %d below are untouched: no solution "
    "file, `status: todo` in `meta.json`." % (done, len(rows), len(todo)),
    "",
    "Breakdown: " + ", ".join(f"{n} {d}" for d, n in sorted(bydiff.items())) + ".",
    "",
    "## Process",
    "",
    "`tools/SOLVER-BRIEF.md` is the contract. The short version:",
    "",
    "```bash",
    "python3 tools/next_work.py 8 --label <who>   # claim a batch, collision-free",
    "python3 tools/lcget.py <slug> --full         # real statement, never WebFetch the problem page",
    "python3 tools/verify.py <slug>...            # must pass before status: done",
    "```",
    "",
    "Batch size 6-8 per agent, 3-4 agents at a time. Larger fan-outs were tried and the failure mode",
    "is a session limit killing agents mid-file; smaller batches lose less. Everything an agent",
    "finishes is already committed, so a killed agent costs only its in-flight file.",
    "",
    "Two conventions worth carrying forward, both of which found real bugs:",
    "",
    "- Write hints as things to *check*, not claims to trust. Roughly a third of the per-problem",
    "  hints given during pass 1 were wrong (invented overflows, misattributed traps, wrong",
    "  difficulty), and agents caught them because the brief told them to verify and push back.",
    "- When a plausible wrong solution passes every official sample, keep it as a `SolutionXxxWRONG`",
    "  class with a constructed separating input. When the samples already separate it, say so",
    "  instead of inventing a redundant case.",
    "",
    "## Remaining",
    "",
    "| Slug | Diff | Companies | Topics |",
    "|------|------|-----------|--------|",
]
if broken:
    body[body.index("## Remaining"):body.index("## Remaining")] = [
        "## Broken: committed as verified, but verify.py fails them",
        "",
        "These have solution files and were marked done in error during recovery from a session-limit",
        "kill. Each needs its assert diagnosed and either the solution or the expectation fixed. Do not",
        "weaken an assert without showing the expectation was wrong.",
        "",
    ] + [f"- `{m['slug']}` ({m['difficulty']}): {m.get('review','')}" for m in broken] + [""]
for m in todo:
    comp = ", ".join(sorted(m["companies"])) or "-"
    top = ", ".join((m.get("topics") or [])[:3]) or "-"
    body.append(f"| `{m['slug']}` | {m['difficulty'][0]} | {comp} | {top} |")

os.makedirs(os.path.dirname(OUT), exist_ok=True)
open(OUT, "w").write("\n".join(body) + "\n")
print(f"wrote {OUT}: {len(todo)} remaining, {done}/{len(rows)} done")
