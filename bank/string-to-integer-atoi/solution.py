# string-to-integer-atoi | LC 8 | Medium | https://leetcode.com/problems/string-to-integer-atoi/
# Python earns a file here because the language forces an approach change: ints are arbitrary
# precision, so there is no overflow to guard against mid-accumulation. The whole "clamp before the
# multiply" dance in solution.cpp collapses into one min/max at the very end. That contrast IS the
# lesson: the C++ complexity is a machine-word artifact, not part of the problem.


class Solution:
    def myAtoi(self, s: str) -> int:
        INT_MIN, INT_MAX = -(2**31), 2**31 - 1
        i, n = 0, len(s)
        while i < n and s[i] == " ":                  # the statement lists ' ' only, not \t or \n
            i += 1
        sign = 1
        if i < n and s[i] in "+-":
            sign = -1 if s[i] == "-" else 1
            i += 1
        value = 0
        # NOT str.isdigit(): that is True for '²' and other unicode digits, and int() would
        # then reject them. Explicit range comparison, same as the C++.
        while i < n and "0" <= s[i] <= "9":
            value = value * 10 + (ord(s[i]) - 48)      # can grow past 2^63 with no ill effect
            i += 1
        return max(INT_MIN, min(INT_MAX, sign * value))


if __name__ == "__main__":
    INT_MIN, INT_MAX = -(2**31), 2**31 - 1
    cases = [
        ("42", 42),                                   # sample 1
        ("   -042", -42),                             # sample 2
        ("1337c0d3", 1337),                           # sample 3
        ("0-1", 0),                                   # sample 4
        ("words and 987", 0),                         # sample 5
        ("", 0),
        ("   ", 0),
        ("+", 0),                                     # lone sign, no digits
        ("-", 0),
        ("+-12", 0),
        ("-+12", 0),
        ("  +  413", 0),                              # space after the sign
        ("+1", 1),
        ("-0", 0),
        ("3.14159", 3),                               # '.' terminates
        (".1", 0),
        ("  0000000000012345678", 12345678),
        ("-000000000000000000001", -1),
        ("2147483647", INT_MAX),                      # exactly INT_MAX
        ("2147483648", INT_MAX),
        ("-2147483648", INT_MIN),                     # exactly INT_MIN
        ("-2147483647", -2147483647),
        ("-2147483649", INT_MIN),
        ("91283472332", INT_MAX),
        ("-91283472332", INT_MIN),
        ("9223372036854775808", INT_MAX),             # past 64 bits, a non-issue in Python
        ("9" * 200, INT_MAX),                         # s.length at the stated max
        ("-" + "9" * 199, INT_MIN),
        (" " * 150 + "-49", -49),
    ]
    for s, want in cases:
        got = Solution().myAtoi(s)
        assert got == want, f"myAtoi({s!r}) = {got}, want {want}"
    print("string-to-integer-atoi: ok")
