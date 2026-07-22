# valid-perfect-square | LC 367 | Easy | https://leetcode.com/problems/valid-perfect-square/
# Python earns a file here because the entire difficulty of the C++ version disappears. num can be
# 2^31 - 1, so the C++ binary search either caps the range at 46340 or holds mid*mid in a long long
# or it silently wraps and returns a wrong answer (see SolutionWrongInt in solution.cpp). Python
# ints are arbitrary precision, so mid * mid is exact at any size: no cap, no cast, no guard, and
# the search can run over the full [1, num] that C++ cannot afford. Same algorithm, different amount
# of code, and the difference is the language, not the style.
# math.isqrt is a built-in square root, so it is banned in the solution. It is used in main only as
# an independent oracle.


class Solution:
    def isPerfectSquare(self, num: int) -> bool:
        lo, hi = 1, num                               # no cap needed, mid * mid never overflows
        while lo <= hi:
            mid = (lo + hi) // 2                      # lo + hi cannot overflow either
            sq = mid * mid
            if sq == num:
                return True
            if sq < num:
                lo = mid + 1
            else:
                hi = mid - 1
        return False


class SolutionNewton:
    """Integer Newton on f(r) = r^2 - num. Converges down to floor(sqrt(num)) and stops."""

    def isPerfectSquare(self, num: int) -> bool:
        r = num
        while r * r > num:
            r = (r + num // r) // 2
        return r * r == num


if __name__ == "__main__":
    from math import isqrt

    def both(n: int) -> bool:
        a = Solution().isPerfectSquare(n)
        b = SolutionNewton().isPerfectSquare(n)
        assert a == b, n
        return a

    assert both(16) is True                           # sample 1
    assert both(14) is False                          # sample 2
    assert both(1) is True                            # low bound of num
    assert both(2) is False
    assert both(2147395600) is True                   # 46340^2, the largest square below 2^31
    assert both(2147483647) is False                  # num at its upper bound
    assert both(93025) is True                        # 305^2, where the C++ int-overflow bug shows
    # every value in a small window, against isqrt as an independent oracle
    for n in range(1, 3000):
        assert both(n) == (isqrt(n) ** 2 == n), n
    # squares and their neighbours across the whole legal range
    for r in range(1, 46341, 971):
        s = r * r
        assert both(s) is True
        assert both(s + 1) is False
        if s - 1 >= 1:
            assert both(s - 1) is False
    print("valid-perfect-square: ok")
