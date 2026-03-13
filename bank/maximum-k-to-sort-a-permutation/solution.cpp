// maximum-k-to-sort-a-permutation | LC 3644 | Medium |
// https://leetcode.com/problems/maximum-k-to-sort-a-permutation/
// Approaches: 1) AND of every value that is out of place, O(n)  <- primary
//             (the tests carry an exhaustive BFS over all permutations for n <= 6, and a constructive
//              replay that actually sorts with the returned k, since there is only one real idea)
//
// Upper bound. Every misplaced value has to take part in at least one swap, and a swap involving v
// requires v AND w == k, which forces k to be a submask of v. So k is a submask of every misplaced
// value, hence a submask of their AND, hence numerically <= that AND.
//
// The bound is reached. Let k be that AND. k <= n-1, so the VALUE k is itself somewhere in the array
// (nums is a permutation of 0..n-1), and for every misplaced v we have k AND v == k because k is a
// submask of v. Use the value k as a blank tile: while the array is unsorted, look at the index p
// where k currently sits. If p == k, swap k with any misplaced value (legal, submask). Otherwise the
// value that belongs at index p is p itself, p is misplaced (k is sitting there), so k is a submask of
// p and swapping them is legal; it puts p home and moves the blank on. Each swap places one value
// permanently, so this terminates sorted. Hence the answer is exactly the AND.
//
// Edge case spelled out by the statement: an already sorted array returns 0, not the AND of an empty
// set. That is the one line a from-the-hint implementation forgets, since the natural accumulator
// starts at all-ones.
//
// Worth noting what k = 0 means: value 0 is in the array and 0 AND anything is 0, so k = 0 can always
// sort, which is why the answer is never -1.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: bitwise AND of the misplaced values. Time O(n), Space O(1). PRIMARY.
class Solution {
public:
    int sortPermutation(vector<int>& nums) {
        int k = -1;  // all ones, the identity for AND
        for (int i = 0; i < (int)nums.size(); ++i)
            if (nums[i] != i) k &= nums[i];
        return k < 0 ? 0 : k;  // k < 0 only when nothing was misplaced: already sorted
    }
};

#ifndef LEETCODE_SUBMIT
namespace {
// Replay the constructive argument: with the value k as a blank tile, sort the array using only legal
// swaps, O(n) swaps total. A false means this strategy hit an illegal swap; the exhaustive BFS below
// is what actually decides sortability.
bool sortsWith(vector<int> nums, int k) {
    int n = nums.size();
    if (k >= n) return false;
    vector<int> at(n);  // value -> index
    for (int i = 0; i < n; ++i) at[nums[i]] = i;
    long long guard = 4LL * n + 10;
    for (int i = 0; i < n; ++i) {
        while (nums[i] != i) {
            if (--guard < 0) return false;
            int p = at[k];               // where the blank sits
            int partner = (p == k) ? i   // blank is home, displace the misplaced value at i
                                   : at[p];  // otherwise send value p home and move the blank there
            if ((nums[p] & nums[partner]) != k) return false;
            swap(at[nums[p]], at[nums[partner]]);
            swap(nums[p], nums[partner]);
        }
    }
    return true;
}

// For every permutation of 0..n-1 and every k, decide sortability by BFS from the sorted array
// (swaps are reversible, so reachable-from-sorted == sortable). Then check the answer is the max k.
void exhaustive(int n) {
    vector<int> base(n);
    iota(base.begin(), base.end(), 0);
    vector<vector<int>> perms;
    vector<int> cur = base;
    do perms.push_back(cur);
    while (next_permutation(cur.begin(), cur.end()));
    map<vector<int>, int> id;
    for (int i = 0; i < (int)perms.size(); ++i) id[perms[i]] = i;

    vector<int> best(perms.size(), -1);
    for (int k = 0; k < n; ++k) {  // k <= n-1: any legal k is a submask of some value <= n-1
        vector<char> vis(perms.size(), 0);
        queue<int> q;
        vis[id[base]] = 1;
        q.push(id[base]);
        while (!q.empty()) {
            vector<int> p = perms[q.front()];
            q.pop();
            for (int i = 0; i < n; ++i)
                for (int j = i + 1; j < n; ++j)
                    if ((p[i] & p[j]) == k) {
                        vector<int> nxt = p;
                        swap(nxt[i], nxt[j]);
                        int t = id[nxt];
                        if (!vis[t]) {
                            vis[t] = 1;
                            q.push(t);
                        }
                    }
        }
        for (size_t t = 0; t < perms.size(); ++t)
            if (vis[t]) best[t] = max(best[t], k);
    }

    for (size_t t = 0; t < perms.size(); ++t) {
        int want = (perms[t] == base) ? 0 : best[t];  // the statement pins the sorted case to 0
        assert(want >= 0);
        vector<int> a = perms[t];
        assert(Solution().sortPermutation(a) == want);
        assert(sortsWith(perms[t], want));
    }
}
}  // namespace

int main() {
    {  // sample 1
        vector<int> a{0, 3, 2, 1};
        assert(Solution().sortPermutation(a) == 1);
    }
    {  // sample 2
        vector<int> a{0, 1, 3, 2};
        assert(Solution().sortPermutation(a) == 2);
    }
    {  // sample 3: 0 is misplaced, so the AND collapses to 0
        vector<int> a{3, 2, 1, 0};
        assert(Solution().sortPermutation(a) == 0);
    }
    {  // already sorted: 0 by definition, not the empty AND (which would be -1 / all ones)
        vector<int> a{0, 1, 2, 3};
        assert(Solution().sortPermutation(a) == 0);
        vector<int> b{0};
        assert(Solution().sortPermutation(b) == 0);
    }
    {  // a 3-cycle of 3, 5, 7 with everything else home. No two of them AND to their common AND of 1
        // pairwise the same way, and the sort has to route through the value 1 as a blank tile.
        vector<int> a{0, 1, 2, 5, 4, 7, 6, 3};
        assert(Solution().sortPermutation(a) == 1);
        assert(sortsWith(a, 1));
        assert(!sortsWith(a, 3));  // value 5 could never move: 3 is not a submask of 5
    }
    {  // two misplaced values sharing every bit but one
        vector<int> a{0, 1, 2, 3, 4, 5, 7, 6};
        assert(Solution().sortPermutation(a) == 6);
        assert(sortsWith(a, 6));
    }
    {  // n = 1 and n = 2, the smallest cases
        vector<int> a{0};
        assert(Solution().sortPermutation(a) == 0);
        vector<int> b{1, 0};
        assert(Solution().sortPermutation(b) == 0);  // 1 AND 0 == 0
    }

    // exhaustive over every permutation of 0..n-1 for n up to 6, against BFS reachability
    for (int n = 1; n <= 6; ++n) exhaustive(n);

    // n at the stated limit. Only the top two values are swapped, so the answer is their AND and the
    // scan must not be fooled by the 99998 values that are already home.
    {
        int n = 100000;
        vector<int> big(n);
        iota(big.begin(), big.end(), 0);
        swap(big[n - 1], big[n - 2]);
        int want = (n - 1) & (n - 2);
        auto a = big;
        assert(Solution().sortPermutation(a) == want);
        assert(sortsWith(big, want));
    }
    {  // n at the limit, fully reversed: 0 is misplaced so the answer is 0
        int n = 100000;
        vector<int> big(n);
        for (int i = 0; i < n; ++i) big[i] = n - 1 - i;
        auto a = big;
        assert(Solution().sortPermutation(a) == 0);
    }

    puts("maximum-k-to-sort-a-permutation: ok");
}
#endif
