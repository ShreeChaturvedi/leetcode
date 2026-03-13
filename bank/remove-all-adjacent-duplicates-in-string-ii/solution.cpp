// remove-all-adjacent-duplicates-in-string-ii | LC 1209 | Medium | https://leetcode.com/problems/remove-all-adjacent-duplicates-in-string-ii/
// Repeatedly delete any run of k equal adjacent letters until none remain.
// Approaches: 1) rescan-and-erase until a pass finds nothing, O(n^2/k)
//             2) run-length stack of (char, count), one pass  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: run-length stack, one pass. Time O(n), Space O(n). PRIMARY.
// The whole problem is that a deletion can create a NEW run by gluing the two sides together
// ("deeedbbcccbdaa" -> the b's only reach 3 after "ccc" goes). A stack handles that for free: the
// element under the popped run is exactly the left neighbour that just became adjacent to the right
// side, and it is already carrying its own count.
// Store counts, not repeated characters. k can be 10^4, so a stack of individual characters still
// works but the count field is what makes "did this run just hit k" an O(1) test instead of a scan.
// Implemented on the answer buffer itself: out holds the surviving characters, cnt[i] is the length
// of the run ending at out[i], so popping is a resize.
class Solution {
public:
    string removeDuplicates(string s, int k) {
        string out;
        vector<int> cnt;                        // cnt[i] = run length of out[i] counting leftward
        out.reserve(s.size());
        cnt.reserve(s.size());
        for (char c : s) {
            if (!out.empty() && out.back() == c) cnt.push_back(cnt.back() + 1);
            else cnt.push_back(1);
            out.push_back(c);
            if (cnt.back() == k) {              // drop the whole run; out.back() is now its left neighbour
                out.resize(out.size() - k);
                cnt.resize(cnt.size() - k);
            }
        }
        return out;
    }
};

// ===== Approach 1: rescan and erase. Time O(n^2/k), Space O(n). Kept for the derivation.
// Find the first run of length k, cut it, start over. Restarting is what makes it quadratic, and it
// is also the thing the stack removes: after a cut only the join point can change, not the prefix.
class SolutionRescan {
public:
    string removeDuplicates(string s, int k) {
        bool changed = true;
        while (changed) {
            changed = false;
            for (size_t i = 0; i + k <= s.size(); ++i) {
                size_t j = i;
                while (j < s.size() && s[j] == s[i]) ++j;
                if (j - i >= (size_t)k) { s.erase(i, k); changed = true; break; }
                i = j - 1;
            }
        }
        return s;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    assert(Solution().removeDuplicates("abcd", 2) == "abcd");                 // sample 1
    assert(Solution().removeDuplicates("deeedbbcccbdaa", 3) == "aa");         // sample 2, cascading
    assert(Solution().removeDuplicates("pbbcggttciiippooaais", 2) == "ps");   // sample 3
    assert(SolutionRescan().removeDuplicates("abcd", 2) == "abcd");
    assert(SolutionRescan().removeDuplicates("deeedbbcccbdaa", 3) == "aa");
    assert(SolutionRescan().removeDuplicates("pbbcggttciiippooaais", 2) == "ps");

    assert(Solution().removeDuplicates("a", 2) == "a");                       // n < k, nothing can go
    assert(Solution().removeDuplicates("aaaa", 2) == "");                     // everything cancels
    assert(Solution().removeDuplicates("aaaaa", 2) == "a");                   // odd leftover
    assert(Solution().removeDuplicates("aaaa", 5) == "aaaa");                 // run shorter than k

    // The case a "delete every maximal run of length >= k, once" reading gets wrong: after "bb" goes,
    // the two a's meet and must also go, exposing the c's.
    assert(Solution().removeDuplicates("ccabbacc", 2) == "");

    // A run longer than k deletes only k at a time, leaving the remainder in place.
    assert(Solution().removeDuplicates("aaaaab", 3) == "aab");

    {   // stress: 10^5 characters, 25000 groups of "aaaa" with k = 4, every one of them vanishes.
        // The rescan variant would be ~10^9 character moves here, so only the stack runs it.
        string s;
        for (int i = 0; i < 25000; ++i) s += "aaaa";
        assert(Solution().removeDuplicates(s, 4) == "");
    }
    {   // nested cancellation: the outer q's are only adjacent after everything inside them is gone.
        assert(Solution().removeDuplicates("qaabbq", 2) == "");
        assert(SolutionRescan().removeDuplicates("qaabbq", 2) == "");
        string s;                                    // aabbcc...zz, 26 independent pairs
        for (char c = 'a'; c <= 'z'; ++c) s += string(2, c);
        assert(Solution().removeDuplicates(s, 2) == "");
    }
    {   // k = 10^4 with exactly one full run and one run one short of it
        string s = string(10000, 'a') + string(9999, 'b');
        assert(Solution().removeDuplicates(s, 10000) == string(9999, 'b'));
    }
    puts("remove-all-adjacent-duplicates-in-string-ii: ok");
}
#endif
