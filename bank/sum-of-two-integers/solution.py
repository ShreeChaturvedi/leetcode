# sum-of-two-integers | LC 371 | Medium | https://leetcode.com/problems/sum-of-two-integers/
# Earns a Python file: the language forces an approach change. Python ints are arbitrary precision, so
# the C++ carry loop never terminates on a negative input. `(a & b) << 1` keeps growing a sign-extended
# infinite string of 1 bits and `b` never reaches 0. The fix is to simulate the 32-bit register by hand:
# mask every intermediate to 32 bits, then convert the resulting bit pattern back to a signed value.
# That masking and the two's-complement fixup have no counterpart in the C++ version.

MASK = 0xFFFFFFFF
MAX_INT = 0x7FFFFFFF


# ===== Approach 1: carry propagation inside an explicit 32-bit window. Time O(1), Space O(1). PRIMARY.
class Solution:
    def getSum(self, a: int, b: int) -> int:
        a &= MASK
        b &= MASK
        while b:
            a, b = (a ^ b) & MASK, ((a & b) << 1) & MASK
        # a is now a 32-bit pattern. If the sign bit is set, read it as two's complement:
        # ~(a ^ MASK) flips the low 32 bits and lets Python's own sign extension supply the rest.
        return a if a <= MAX_INT else ~(a ^ MASK)


# ===== Approach 2: same recurrence, recursive, same masking obligation.
class SolutionRecursive:
    def getSum(self, a: int, b: int) -> int:
        a &= MASK
        b &= MASK
        if b == 0:
            return a if a <= MAX_INT else ~(a ^ MASK)
        return self.getSum(a ^ b, (a & b) << 1)


if __name__ == "__main__":
    def check(a, b):
        want = a + b
        assert Solution().getSum(a, b) == want, (a, b)
        assert SolutionRecursive().getSum(a, b) == want, (a, b)

    check(1, 2)                                  # sample 1
    check(2, 3)                                  # sample 2
    check(0, 0)
    check(-1, 1)                                 # the case an unmasked Python loop hangs on
    check(-1, -1)                                # both negative: masking is what makes this terminate
    check(-1000, -1000)                          # stated lower bound
    check(1000, 1000)                            # stated upper bound
    check(-2, 3)
    check(3, -7)
    for x in range(-60, 61):                     # exhaustive small grid, all four sign quadrants
        for y in range(-60, 61):
            check(x, y)
    for x in range(-1000, 1001, 7):              # full stated range
        for y in range(-1000, 1001, 13):
            check(x, y)
    print("sum-of-two-integers: ok")
