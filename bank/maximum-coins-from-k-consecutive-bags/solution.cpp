// maximum-coins-from-k-consecutive-bags | LC 3413 | Medium | https://leetcode.com/problems/maximum-coins-from-k-consecutive-bags/
// Approaches: 1) brute force over every position (only viable on tiny coordinates, used as the oracle)
//             2) sliding window over the segments, anchored left then right  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: two sliding windows over the segments. Time O(n log n), Space O(1). PRIMARY.
// Coordinates run to 1e9 so nothing can be materialized per position; only the <= 1e5 segments
// exist. Key fact: an optimal window can always be slid until one of its ends is flush with a
// segment end, because between two such events the total is linear in the offset, so an extreme
// is optimal. So it is enough to try every window starting at some l_i, and every window ending
// at some r_i.
// The right-anchored pass is the left-anchored pass on mirrored coordinates: map [l,r,c] to
// [-r,-l,c]. Same code, no second near-duplicate loop to keep in sync.
class Solution {
    // best total over windows whose left end sits exactly on some segment's l
    static long long scan(vector<array<long long,3>> seg, long long k) {
        sort(seg.begin(), seg.end());
        int n = seg.size();
        long long ans = 0, cur = 0;     // cur = coins of segments fully inside the window, indices [l, r)
        int r = 0;
        for (int i = 0; i < n; ++i) {
            if (r < i) { r = i; cur = 0; }              // window jumped past everything held
            long long start = seg[i][0], last = start + k - 1;
            while (r < n && seg[r][1] <= last) { cur += (seg[r][1] - seg[r][0] + 1) * seg[r][2]; ++r; }
            long long total = cur;
            if (r < n && seg[r][0] <= last) total += (last - seg[r][0] + 1) * seg[r][2];  // partial tail
            ans = max(ans, total);
            if (r > i) cur -= (seg[i][1] - seg[i][0] + 1) * seg[i][2];                    // drop the head
        }
        return ans;
    }
public:
    long long maximumCoins(vector<vector<int>>& coins, int k) {
        vector<array<long long,3>> fwd, rev;
        fwd.reserve(coins.size());
        rev.reserve(coins.size());
        for (const auto& c : coins) {
            fwd.push_back({c[0], c[1], c[2]});
            rev.push_back({-(long long)c[1], -(long long)c[0], c[2]});
        }
        return max(scan(fwd, k), scan(rev, k));
    }
};

// ===== Approach 1: brute force over every start position. Time O(range), Space O(range).
// Only usable when the coordinates are small. Kept as the oracle for the randomized tests.
class SolutionBrute {
public:
    long long maximumCoins(vector<vector<int>>& coins, int k) {
        int hi = 0;
        for (const auto& c : coins) hi = max(hi, c[1]);
        vector<long long> val(hi + 2 + k, 0);
        for (const auto& c : coins)
            for (int p = c[0]; p <= c[1]; ++p) val[p] = c[2];
        long long cur = 0, ans = 0;
        int N = val.size();
        for (int i = 0; i < N; ++i) {
            cur += val[i];
            if (i >= k) cur -= val[i - k];
            ans = max(ans, cur);
        }
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    { vector<vector<int>> c{{8,10,1},{1,3,2},{5,6,4}};
      assert(Solution().maximumCoins(c, 4) == 10);
      assert(SolutionBrute().maximumCoins(c, 4) == 10); }
    { vector<vector<int>> c{{1,10,3}};
      assert(Solution().maximumCoins(c, 2) == 6);
      assert(SolutionBrute().maximumCoins(c, 2) == 6); }
    // k bigger than everything: the window swallows all segments
    { vector<vector<int>> c{{1,2,5},{100,101,7}};
      assert(Solution().maximumCoins(c, 1000) == 2*5 + 2*7); }
    // k == 1: the answer is just the richest segment's per-bag value
    { vector<vector<int>> c{{1,2,5},{100,101,7}};
      assert(Solution().maximumCoins(c, 1) == 7); }
    // one segment far longer than k: the best window sits entirely inside it
    { vector<vector<int>> c{{1,1000000000,1000}};
      assert(Solution().maximumCoins(c, 1000000000) == 1000000000LL * 1000); }
    // the right-anchored pass is the one that matters here: the rich segment ends at 10, and
    // the best 3-window is [8,10], which starts at no segment's l.
    { vector<vector<int>> c{{1,10,1},{11,20,100}};
      assert(Solution().maximumCoins(c, 3) == 300);          // [11,13]
      assert(Solution().maximumCoins(c, 12) == 10*100 + 2*1);// [9,20]: two cheap bags plus all ten rich
      assert(SolutionBrute().maximumCoins(c, 12) == 10*100 + 2*1); }
    // gaps only: nothing but empty space between two segments
    { vector<vector<int>> c{{1,1,5},{1000,1000,5}};
      assert(Solution().maximumCoins(c, 2) == 5);
      assert(SolutionBrute().maximumCoins(c, 2) == 5); }
    // input order is not sorted and must not be assumed
    { vector<vector<int>> c{{20,21,3},{1,2,9},{10,12,4}};
      assert(Solution().maximumCoins(c, 5) == SolutionBrute().maximumCoins(c, 5)); }
    // randomized cross-check against the per-position oracle
    { mt19937 rng(3413);
      for (int trial = 0; trial < 500; ++trial) {
          // build non-overlapping segments by walking right with random gaps
          int pos = 1 + rng() % 3;
          int cnt = 1 + rng() % 6;
          vector<vector<int>> c;
          for (int i = 0; i < cnt; ++i) {
              int len = 1 + rng() % 5;
              c.push_back({pos, pos + len - 1, 1 + (int)(rng() % 10)});
              pos += len + rng() % 4;
          }
          shuffle(c.begin(), c.end(), rng);
          int k = 1 + rng() % 25;
          long long a = Solution().maximumCoins(c, k);
          long long b = SolutionBrute().maximumCoins(c, k);
          assert(a == b);
      } }
    // n at the stated limit with 1e9 coordinates: must run fast and stay in long long
    { int n = 100000;
      vector<vector<int>> c;
      c.reserve(n);
      long long pos = 1;
      for (int i = 0; i < n; ++i) { c.push_back({(int)pos, (int)(pos + 9), 1000}); pos += 20; }
      // any window of 1e6 bags covers half of its span in coins: 10 of every 20 positions
      long long got = Solution().maximumCoins(c, 1000000);
      assert(got == 500000LL * 1000 + 0);   // 500000 paying bags at 1000 each
    }
    puts("maximum-coins-from-k-consecutive-bags: ok");
}
#endif
