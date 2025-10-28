# partition-equal-subset-sum | LC 416 | Medium | https://leetcode.com/problems/partition-equal-subset-sum/
# Python earns a file here for an optimization C++ cannot express as cleanly: an ordinary int is an
# arbitrary-width bit vector, so the reachable-sum set is one integer and adding an item is one
# shift-or. C++ needs bitset<N> with N fixed at compile time from the constraints (see solution.cpp);
# Python sizes itself, so the same trick works when the sum bound is not known ahead of time.
from typing import List


class Solution:
    def canPartition(self, nums: List[int]) -> bool:
        total = sum(nums)
        if total % 2:
            return False                              # cannot split an odd total
        reach = 1                                     # bit t set == total t is reachable; only 0 so far
        for v in nums:
            reach |= reach << v                       # every reachable t also gives t+v
        return bool(reach >> (total // 2) & 1)


class SolutionDP:
    """The explicit 1-D DP, for the comparison. Same recurrence, ~50x slower in Python."""

    def canPartition(self, nums: List[int]) -> bool:
        total = sum(nums)
        if total % 2:
            return False
        half = total // 2
        dp = [False] * (half + 1)
        dp[0] = True
        for v in nums:
            for t in range(half, v - 1, -1):          # descending: each item used at most once
                if dp[t - v]:
                    dp[t] = True
            if dp[half]:
                return True
        return dp[half]


if __name__ == "__main__":
    cases = [
        ([1, 5, 11, 5], True),                        # sample 1
        ([1, 2, 3, 5], False),                        # sample 2, odd total
        ([1], False),                                 # single element
        ([2], False),                                 # even total, still no split
        ([1, 1], True),
        ([100, 100], True),                           # all same
        ([1, 2, 5], False),                           # even total 8, 4 unreachable
        ([2, 2, 3, 5], False),
        ([1, 2, 3, 4, 5, 6, 7], True),                # total 28, half 14
        ([23, 13, 11, 7, 6, 5, 5], True),             # total 70, half 35
        ([100] * 200, True),                          # n and nums[i] both at the limit
        ([3] * 100 + [2], False),                     # even total 302, 151 unreachable from 3s and a 2
        ([99] + [100] * 199, False),                  # total 19999 is odd
    ]
    for nums, want in cases:
        for sol in (Solution(), SolutionDP()):
            got = sol.canPartition(list(nums))
            assert got == want, f"{type(sol).__name__} on {nums[:8]}... = {got}, want {want}"
    print("partition-equal-subset-sum: ok")
