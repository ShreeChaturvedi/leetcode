# top-k-frequent-words | LC 692 | Medium | https://leetcode.com/problems/top-k-frequent-words/
# Python earns a slot here because heapq changes the answer to "how do I invert one key and not the
# other". C++ takes a comparator, so the size-k heap needs the eviction inversion ON TOP of the
# output order (see solution.cpp). Python's heapq takes no comparator at all, and the two ways out
# behave differently:
#   heapq.nsmallest(k, ..., key=...)  SELECTS the k smallest, so the key is just the output order,
#                                     (-count, word), and no second inversion happens.
#   hand-rolled heappushpop           EVICTS the min, so the min must be the worst, and now you need
#                                     (count, <word inverted>) -- and a str cannot be negated the way
#                                     -count negates an int. That wall is the whole lesson.
# Approaches: 1) sorted with key (-count, word), O(n log n)
#             2) heapq.nsmallest with the same key, O(n log k)  <- primary
#             3) hand-rolled size-k heap with a reverse-ordering wrapper, showing what nsmallest hides

import heapq
from collections import Counter
from functools import total_ordering
from typing import List


# ===== Approach 2: nsmallest on the output key. Time O(n log k), Space O(n). PRIMARY.
# The key mixes directions -- count descending, word ascending -- and a tuple handles that only
# because exactly one component is a number. `(-count, word)` is the whole trick; `(-count, -word)`
# does not exist.
# Note that Counter.most_common breaks ties by INSERTION order, not lexicographically, so it is the
# wrong tool here even though it looks like the obvious one.
class Solution:
    def topKFrequent(self, words: List[str], k: int) -> List[str]:
        count = Counter(words)
        return heapq.nsmallest(k, count, key=lambda w: (-count[w], w))


# ===== Approach 1: full sort. Time O(n log n), Space O(n). Cross-check.
class SolutionSort:
    def topKFrequent(self, words: List[str], k: int) -> List[str]:
        count = Counter(words)
        return sorted(count, key=lambda w: (-count[w], w))[:k]


# ===== Approach 3: explicit size-k min-heap. Time O(n log k), Space O(k).
# What nsmallest does internally, spelled out, and it is where the missing comparator bites. The
# heap must pop the WORST candidate, so "worst" has to compare as smallest: lowest count first, and
# among equal counts the lexicographically LARGEST word. A plain (count, word) tuple gets the count
# right and the word exactly backwards, so the word needs a wrapper that reverses str ordering.
@total_ordering
class _RevStr:
    __slots__ = ("s",)

    def __init__(self, s: str) -> None:
        self.s = s

    def __eq__(self, other) -> bool:
        return self.s == other.s

    def __lt__(self, other) -> bool:
        return self.s > other.s          # reversed on purpose


class SolutionHeap:
    def topKFrequent(self, words: List[str], k: int) -> List[str]:
        count = Counter(words)
        heap: List[tuple] = []
        for word, c in count.items():
            heapq.heappush(heap, (c, _RevStr(word)))
            if len(heap) > k:
                heapq.heappop(heap)      # drops the worst survivor
        out = []
        while heap:
            out.append(heapq.heappop(heap)[1].s)
        out.reverse()                    # popped worst-first
        return out


if __name__ == "__main__":
    import random

    # sample 1: "i" and "love" tie at 2, "i" wins lexicographically
    assert Solution().topKFrequent(["i", "love", "leetcode", "i", "love", "coding"], 2) == ["i", "love"]
    # sample 2: four distinct frequencies
    s2 = ["the", "day", "is", "sunny", "the", "the", "the", "sunny", "is", "is"]
    assert Solution().topKFrequent(s2, 4) == ["the", "is", "sunny", "day"]
    for impl in (SolutionSort(), SolutionHeap()):
        assert impl.topKFrequent(["i", "love", "leetcode", "i", "love", "coding"], 2) == ["i", "love"]
        assert impl.topKFrequent(s2, 4) == ["the", "is", "sunny", "day"]

    # Counter.most_common ties by insertion order, which is what this input punishes.
    assert Counter(["b", "a"]).most_common(1)[0][0] == "b"       # the wrong answer, for the record
    assert Solution().topKFrequent(["b", "a"], 1) == ["a"]
    assert SolutionHeap().topKFrequent(["b", "a"], 1) == ["a"]

    # all counts equal and k below the distinct count: the eviction tie-break is the only thing tested
    assert Solution().topKFrequent(["c", "b", "a"], 2) == ["a", "b"]
    assert SolutionHeap().topKFrequent(["c", "b", "a"], 2) == ["a", "b"]

    # frequency outranks the alphabet
    assert Solution().topKFrequent(["z", "z", "a"], 1) == ["z"]

    # prefix words: lexicographic order is not length order
    assert Solution().topKFrequent(["aaa", "aa", "a"], 2) == ["a", "aa"]

    # degenerate: one distinct word, and k = number of distinct words
    assert Solution().topKFrequent(["solo"] * 5, 1) == ["solo"]
    assert Solution().topKFrequent(["x", "y", "x"], 2) == ["x", "y"]

    # randomized agreement over a tie-heavy alphabet, at the stated 500-word limit
    rng = random.Random(7)
    alpha = ["a", "ab", "b", "ba", "c", "cc", "d", "z"]
    for _ in range(400):
        w = [rng.choice(alpha) for _ in range(rng.randint(1, 500))]
        k = rng.randint(1, len(set(w)))
        want = SolutionSort().topKFrequent(w, k)
        assert Solution().topKFrequent(w, k) == want
        assert SolutionHeap().topKFrequent(w, k) == want

    print("top-k-frequent-words: ok")
