#!/usr/bin/env bash
# valid-phone-numbers | LC 193 | Easy | https://leetcode.com/problems/valid-phone-numbers/
# Read from the file file.txt under the current directory and output all valid phone numbers to stdout.
#
# Two accepted shapes: "(xxx) xxx-xxxx" and "xxx-xxx-xxxx". They share the "xxx-xxxx" tail, so the
# alternation only has to cover the head: "(ddd) " or "ddd-".
#
# -x is what does the real work. Without it grep matches a valid number anywhere inside a line, so
# "x987-123-4567" and "987-123-45678" both come back as hits. -x forces the whole line to match, and
# it also rejects stray leading or trailing whitespace (the statement promises there is none, but the
# anchoring is free). -E keeps this to POSIX ERE, so no -P / PCRE dependency.
grep -Ex '(\([0-9]{3}\) |[0-9]{3}-)[0-9]{3}-[0-9]{4}' file.txt
