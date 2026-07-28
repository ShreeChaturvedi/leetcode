# Issues

Open work, written as issue bodies ready to file. This repo has no git remote, so nothing has been
pushed and no GitHub issues exist yet.

| # | Title | Labels |
|---|-------|--------|
| [001](001-remaining-problems.md) | Solve the remaining problems | pass-1, solving |
| [002](002-notes-pass.md) | Pass 2: write notes.md for every solved problem | notes, pass-2 |
| [003](003-verify-sql-gaps.md) | verify.py: two SQL checks that silently cannot fail | tooling, verification |
| [004](004-recheck-early-premium.md) | Re-check 8 Premium problems solved before lcget.py existed | correctness, premium |

001 is generated from `bank/` state. Regenerate it after any solving batch:

```bash
python3 tools/gen_backlog.py
```

## Filing these on GitHub

Each file has YAML front matter with `title` and `labels`. Once a remote exists:

```bash
gh repo create leetcode --private --source=. --remote=origin
for f in docs/issues/0*.md; do
    title=$(sed -n 's/^title: "\(.*\)"$/\1/p' "$f" | head -1)
    labels=$(sed -n 's/^labels: //p' "$f" | head -1)
    gh issue create --title "$title" --label "$labels" \
        --body "$(sed '1,/^---$/d;1,/^---$/d' "$f")"
done
```

Read the script before running it. It creates a repo and files issues, both of which are outward
facing and neither of which has been done yet.
