# reverse-integer | LC 7 | Medium | https://leetcode.com/problems/reverse-integer/
# Why Python earns a slot: ints are arbitrary precision, so the pre-multiply overflow guard that
# drives the C++ solution does not exist here; the 32-bit rule becomes a single range check at the
# end. And Python's // and % floor toward negative infinity, so the C++ digit loop is WRONG when
# ported literally (-123 % 10 is 7, not -3). Different code, not different syntax.
# Approaches: 1) reverse the digit string of abs(x), reapply the sign  <- primary
#             2) digit loop on abs(x), showing the floor-division trap the sign split avoids

INT_MIN, INT_MAX = -(2 ** 31), 2 ** 31 - 1


# ===== Approach 1: string reversal on the magnitude. Time O(log x), Space O(log x). PRIMARY.
# Splitting the sign off first sidesteps floor semantics entirely: abs(x) is non-negative, so its
# decimal digits reverse cleanly and the sign is reattached afterwards.
class Solution:
    def reverse(self, x: int) -> int:
        sign = -1 if x < 0 else 1
        r = sign * int(str(abs(x))[::-1])
        return r if INT_MIN <= r <= INT_MAX else 0


# ===== Approach 2: digit loop. Time O(log x), Space O(1). No string allocation.
# Note the abs(): with a negative x, x % 10 and x // 10 floor, so -123 would yield digits 7, 8, 1
# and never terminate at 0 the way the C++ truncating version does.
class SolutionLoop:
    def reverse(self, x: int) -> int:
        sign = -1 if x < 0 else 1
        n, r = abs(x), 0
        while n:
            n, d = divmod(n, 10)
            r = r * 10 + d
        r *= sign
        return r if INT_MIN <= r <= INT_MAX else 0


if __name__ == "__main__":
    for sol in (Solution(), SolutionLoop()):
        assert sol.reverse(123) == 321                    # sample 1
        assert sol.reverse(-123) == -321                  # sample 2
        assert sol.reverse(120) == 21                     # sample 3, trailing zero disappears
        assert sol.reverse(0) == 0
        assert sol.reverse(7) == 7
        assert sol.reverse(-7) == -7
        assert sol.reverse(100) == 1
        assert sol.reverse(1534236469) == 0               # overflows the 32-bit range
        assert sol.reverse(-1534236469) == 0
        assert sol.reverse(INT_MAX) == 0
        assert sol.reverse(INT_MIN) == 0                  # the floor-division trap, if it existed
        assert sol.reverse(1463847412) == 2147483641      # largest reversal that still fits
        assert sol.reverse(-1463847412) == -2147483641
        assert sol.reverse(2147447412) == 2147447412      # palindrome at the top of the range
        for x in range(1, 100000):                        # reversing twice restores x when no zeros
            if x % 10:
                assert sol.reverse(sol.reverse(x)) == x
    print("reverse-integer: ok")
