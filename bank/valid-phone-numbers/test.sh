#!/usr/bin/env bash
# Builds file.txt in a scratch dir, runs solution.sh there, diffs stdout against the expected list.
# Exits non-zero on any mismatch.
set -u
here=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT

# The mixed case. Only the four lines repeated in want.txt below are valid; everything else is a
# near miss: wrong digit counts, a missing paren, the paren form without its single space, junk
# glued to either end, and a valid number embedded in a longer line.
cat > "$work/all.txt" <<'EOF'
987-123-4567
123 456 7890
(123) 456-7890
000-000-0000
(000) 000-0000
(123)456-7890
(123)  456-7890
123) 456-7890
(123 456-7890
(123) 4567890
(123) 456-789
(123) 456-78901
98-123-4567
9876-123-4567
987-12-4567
987-123-456
987-123-45678
987-1234-567
x987-123-4567
987-123-4567x
(123) 456-7890 and more
call (123) 456-7890
987.123.4567
abc-def-ghij
+1 987-123-4567

EOF
# Whitespace-padded copies, written with printf so the spaces and the tab are visible in the source.
# The statement promises no leading or trailing whitespace, but -x rejects these anyway.
printf ' 987-123-4567\n987-123-4567 \n\t(123) 456-7890\n' >> "$work/all.txt"

cat > "$work/all_want.txt" <<'EOF'
987-123-4567
(123) 456-7890
000-000-0000
(000) 000-0000
EOF

# The sample from the problem statement, kept on its own so a regression shows up as the sample failing.
cat > "$work/sample.txt" <<'EOF'
987-123-4567
123 456 7890
(123) 456-7890
EOF
cat > "$work/sample_want.txt" <<'EOF'
987-123-4567
(123) 456-7890
EOF

# No valid line at all: grep exits 1, and the script must print nothing rather than blow up.
printf '123 456 7890\nnope\n' > "$work/none.txt"
: > "$work/none_want.txt"

fail=0
run_case() {                      # run_case <input> <expected> <label>
    cp "$work/$1" "$work/file.txt"
    ( cd "$work" && bash "$here/solution.sh" ) > "$work/got.txt"
    if ! diff -u "$work/$2" "$work/got.txt" > "$work/diff.txt"; then
        echo "FAIL: $3"
        cat "$work/diff.txt"
        fail=1
    fi
}

run_case all.txt    all_want.txt    "mixed valid / near-miss lines"
run_case sample.txt sample_want.txt "statement sample"
run_case none.txt   none_want.txt   "no valid line, empty output"

if [ "$fail" -ne 0 ]; then
    echo "valid-phone-numbers: FAILED"
    exit 1
fi
echo "valid-phone-numbers: ok"
