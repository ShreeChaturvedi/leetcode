// top-k-frequent-words | LC 692 | Medium | https://leetcode.com/problems/top-k-frequent-words/
// k most frequent words, frequency descending, ties broken by lexicographic order ASCENDING.
// Approaches: 1) count, sort all distinct words by (-freq, word), take k. O(n log n)
//             2) size-k min-heap under a comparator inverted on ONE field only  <- primary, O(n log k)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: size-k heap. Time O(n log k), Space O(n). PRIMARY. Answers the follow-up.
// The whole problem is the comparator, and the reason it is easy to get wrong is that the two sort
// keys point in OPPOSITE directions:
//   frequency  -- higher is better
//   word       -- lexicographically SMALLER is better ("i" beats "love" at equal frequency)
// A plain "most frequent" heap keyed on count alone leaves ties in hash-iteration order, which is
// arbitrary, so it passes both official samples by luck and fails on ["b","a"], k = 1.
//
// Then the size-k trick inverts everything once more. To keep the k best with a heap of size k you
// must be able to evict the WORST, so the heap's top has to be the worst candidate. std::priority_queue
// puts the MAXIMUM under its comparator on top, so the comparator must order "better" as SMALLER:
//
//     comp(a, b) == true  means  "a is better than b"  ->  a sinks, the worst floats to top()
//
// which comes out as `>` on the count and `<` on the word. Exactly one field flips relative to the
// desired output order, and flipping both (the reflex) gives the wrong tie-break.
// Draining the heap yields worst-to-best, so the result is reversed at the end.
class Solution {
public:
    vector<string> topKFrequent(vector<string>& words, int k) {
        unordered_map<string, int> cnt;
        for (auto& w : words) ++cnt[w];

        using Entry = pair<string, int>;                 // (word, count)
        auto better = [](const Entry& a, const Entry& b) {
            if (a.second != b.second) return a.second > b.second;   // inverted: more frequent is "smaller"
            return a.first < b.first;                               // NOT inverted: earlier word is "smaller"
        };
        priority_queue<Entry, vector<Entry>, decltype(better)> pq(better);
        for (auto& e : cnt) {
            pq.push(e);
            if ((int)pq.size() > k) pq.pop();            // drops the worst survivor
        }

        vector<string> out(pq.size());
        for (int i = (int)pq.size() - 1; i >= 0; --i) {  // heap drains worst-first, so fill backwards
            out[i] = pq.top().first;
            pq.pop();
        }
        return out;
    }
};

// ===== Approach 1: count then full sort. Time O(n log n), Space O(n). Kept as the cross-check.
// Here the comparator reads in the output's own direction, no size-k inversion on top of it, which
// is why it is the easier one to get right and the useful reference to test the heap against.
class SolutionSort {
public:
    vector<string> topKFrequent(vector<string>& words, int k) {
        unordered_map<string, int> cnt;
        for (auto& w : words) ++cnt[w];
        vector<pair<string, int>> v(cnt.begin(), cnt.end());
        sort(v.begin(), v.end(), [](const auto& a, const auto& b) {
            if (a.second != b.second) return a.second > b.second;   // frequency descending
            return a.first < b.first;                               // then word ascending
        });
        v.resize(min<size_t>(k, v.size()));
        vector<string> out;
        out.reserve(v.size());
        for (auto& p : v) out.push_back(p.first);
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // sample 1: "i" and "love" both appear twice, "i" first on the tie-break
        vector<string> w{"i", "love", "leetcode", "i", "love", "coding"};
        vector<string> want{"i", "love"};
        assert(Solution().topKFrequent(w, 2) == want);
        assert(SolutionSort().topKFrequent(w, 2) == want);
    }
    {   // sample 2: four distinct frequencies, no tie at all
        vector<string> w{"the", "day", "is", "sunny", "the", "the", "the", "sunny", "is", "is"};
        vector<string> want{"the", "is", "sunny", "day"};
        assert(Solution().topKFrequent(w, 4) == want);
        assert(SolutionSort().topKFrequent(w, 4) == want);
    }
    {   // SEPARATING CASE for a count-only heap: both frequencies are 1, so only the tie-break
        // decides, and hash iteration order decides it wrongly about half the time.
        vector<string> w{"b", "a"};
        vector<string> want{"a"};
        assert(Solution().topKFrequent(w, 1) == want);
        assert(SolutionSort().topKFrequent(w, 1) == want);
    }
    {   // SEPARATING CASE for inverting the word comparison too: all counts equal, k below the
        // number of distinct words, so the heap must EVICT the lexicographically largest.
        // Inverting both fields returns {"c","b"} here (verified).
        vector<string> w{"c", "b", "a"};
        vector<string> want{"a", "b"};
        assert(Solution().topKFrequent(w, 2) == want);
        assert(SolutionSort().topKFrequent(w, 2) == want);
    }
    {   // SEPARATING CASE for sorting by word first: frequency outranks the alphabet.
        vector<string> w{"z", "z", "a"};
        vector<string> want{"z"};
        assert(Solution().topKFrequent(w, 1) == want);
    }
    {   // ties on both sides of the cut, and the output order across frequency groups
        vector<string> w{"b", "b", "b", "a", "a", "a", "d", "d", "c", "c"};
        vector<string> want{"a", "b", "c", "d"};
        assert(Solution().topKFrequent(w, 4) == want);
        assert(SolutionSort().topKFrequent(w, 4) == want);
    }
    {   // k equals the number of distinct words (the top of its stated range), and k = 1
        vector<string> w{"x", "y", "x"};
        assert((Solution().topKFrequent(w, 2) == vector<string>{"x", "y"}));
        assert((Solution().topKFrequent(w, 1) == vector<string>{"x"}));
    }
    {   // one word repeated, the degenerate single-distinct-word input
        vector<string> w(5, "solo");
        assert((Solution().topKFrequent(w, 1) == vector<string>{"solo"}));
    }
    {   // prefix words, where lexicographic order is not the same as length order
        vector<string> w{"aaa", "aa", "a"};
        assert((Solution().topKFrequent(w, 2) == vector<string>{"a", "aa"}));
    }
    {   // randomized agreement, heap vs full sort, over a tie-heavy alphabet at the stated limit
        // of 500 words. Small alphabet on purpose: ties are where the comparator breaks.
        mt19937 rng(7);
        vector<string> alpha{"a", "ab", "b", "ba", "c", "cc", "d", "z"};
        for (int trial = 0; trial < 400; ++trial) {
            int n = 1 + (int)(rng() % 500);
            vector<string> w;
            w.reserve(n);
            for (int i = 0; i < n; ++i) w.push_back(alpha[rng() % alpha.size()]);
            int distinct = (int)set<string>(w.begin(), w.end()).size();
            int k = 1 + (int)(rng() % distinct);
            assert(Solution().topKFrequent(w, k) == SolutionSort().topKFrequent(w, k));
        }
    }
    puts("top-k-frequent-words: ok");
}
#endif
