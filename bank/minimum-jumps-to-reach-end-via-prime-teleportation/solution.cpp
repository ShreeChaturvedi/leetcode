// minimum-jumps-to-reach-end-via-prime-teleportation | LC 3629 | Medium | https://leetcode.com/problems/minimum-jumps-to-reach-end-via-prime-teleportation/
// Approaches: 1) BFS with one shared bucket per prime, consumed once. O(V log log V + n log V)  <- primary
//             2) BFS over an explicit O(n^2) edge list, the definition, used as the oracle
//
// Every move costs 1, so it is a plain unweighted BFS. The only real work is not materializing
// the teleport edges: if k indices all hold multiples of 2 and m indices hold the value 2, the
// definition has k*m edges. Bucketing by prime and deleting the bucket the first time it is
// used collapses that to k+m, and deleting is safe because a bucket's first use happens at the
// smallest distance any node holding that prime has, so every index in it gets its final
// distance right then.
//
// READ THE STATEMENT, NOT THE HINT. LeetCode's third hint says to enqueue bucket[p] "for each
// prime p dividing nums[i]". That is wrong and the statement's own example 3 refutes it:
// nums = [4,6,5,8] has answer 3, but 2 divides nums[0] = 4, so the hint's rule would teleport
// 0 -> 3 for an answer of 1. Teleportation requires nums[i] to *be* a prime, not to have one
// as a factor. main() pins both readings.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: BFS, prime -> indices buckets, each bucket consumed once. PRIMARY.
// Time O(V log log V + n log V + n) with V = max(nums) <= 1e6, Space O(V + n * omega(V)),
// where omega <= 7 since 2*3*5*7*11*13*17 = 510510 already exceeds 1e6 when multiplied by 19.
class Solution {
public:
    int minJumps(vector<int>& nums) {
        int n = (int)nums.size();
        if (n == 1) return 0;
        int mx = *max_element(nums.begin(), nums.end());
        vector<int> spf(mx + 1);
        iota(spf.begin(), spf.end(), 0);
        for (int i = 2; (long long)i * i <= mx; ++i)
            if (spf[i] == i)
                for (int j = i * i; j <= mx; j += i)
                    if (spf[j] == j) spf[j] = i;

        // A prime only matters if some index actually holds it as its value; otherwise no one
        // can ever teleport on it and its bucket is dead weight.
        vector<char> isSource(mx + 1, 0);
        for (int v : nums) if (v > 1 && spf[v] == v) isSource[v] = 1;

        unordered_map<int, vector<int>> bucket;
        for (int j = 0; j < n; ++j)
            for (int v = nums[j]; v > 1; ) {
                int p = spf[v];
                if (isSource[p]) bucket[p].push_back(j);
                while (v % p == 0) v /= p;
            }

        vector<int> dist(n, -1);
        dist[0] = 0;
        queue<int> q;
        q.push(0);
        while (!q.empty()) {
            int i = q.front(); q.pop();
            if (i == n - 1) return dist[i];
            for (int j : {i - 1, i + 1})
                if (j >= 0 && j < n && dist[j] < 0) { dist[j] = dist[i] + 1; q.push(j); }
            int v = nums[i];
            if (v > 1 && spf[v] == v) {                     // nums[i] is itself prime
                auto it = bucket.find(v);
                if (it != bucket.end()) {
                    for (int j : it->second)
                        if (dist[j] < 0) { dist[j] = dist[i] + 1; q.push(j); }
                    bucket.erase(it);                       // never needed again
                }
            }
        }
        return dist[n - 1];                                 // unreachable: adjacency spans the array
    }
};

// ===== Approach 2: the definition, spelled out. Time O(n^2), Space O(n^2) edges implicit.
// Kept as the oracle for the randomized cross-check in main(), and because it is what the
// bucketing above has to be proved equal to. Too slow for n = 1e5.
class SolutionBrute {
public:
    int minJumps(vector<int>& nums) {
        int n = (int)nums.size();
        if (n == 1) return 0;
        auto isPrime = [](int v) {
            if (v < 2) return false;
            for (int d = 2; (long long)d * d <= v; ++d) if (v % d == 0) return false;
            return true;
        };
        vector<int> dist(n, -1);
        dist[0] = 0;
        queue<int> q;
        q.push(0);
        while (!q.empty()) {
            int i = q.front(); q.pop();
            if (i == n - 1) return dist[i];
            for (int j : {i - 1, i + 1})
                if (j >= 0 && j < n && dist[j] < 0) { dist[j] = dist[i] + 1; q.push(j); }
            if (isPrime(nums[i]))
                for (int j = 0; j < n; ++j)
                    if (j != i && dist[j] < 0 && nums[j] % nums[i] == 0) { dist[j] = dist[i] + 1; q.push(j); }
        }
        return dist[n - 1];
    }
};

#ifndef LEETCODE_SUBMIT
// The reading LeetCode's hint 3 describes: teleport on any prime factor of nums[i]. Present
// only to show it contradicts the statement's example 3, never as an answer.
static int hintReadingWRONG(vector<int> nums) {
    int n = (int)nums.size();
    if (n == 1) return 0;
    vector<int> dist(n, -1);
    dist[0] = 0;
    queue<int> q;
    q.push(0);
    while (!q.empty()) {
        int i = q.front(); q.pop();
        if (i == n - 1) return dist[i];
        for (int j : {i - 1, i + 1})
            if (j >= 0 && j < n && dist[j] < 0) { dist[j] = dist[i] + 1; q.push(j); }
        for (int v = nums[i], p = 2; v > 1; ++p) {
            if ((long long)p * p > v) p = v;
            if (v % p) continue;
            while (v % p == 0) v /= p;
            for (int j = 0; j < n; ++j)
                if (j != i && dist[j] < 0 && nums[j] % p == 0) { dist[j] = dist[i] + 1; q.push(j); }
        }
    }
    return dist[n - 1];
}

static void both(vector<int> nums, int want) {
    assert(Solution().minJumps(nums) == want);
    assert(SolutionBrute().minJumps(nums) == want);
}

int main() {
    // Samples. In 1: step 0->1, then nums[1]=2 is prime and 6 % 2 == 0, so teleport to index 3.
    both({1, 2, 4, 6}, 2);
    both({2, 3, 4, 7, 9}, 2);
    // Sample 3: nothing to teleport on, so walk. This is the case that refutes the hint.
    both({4, 6, 5, 8}, 3);
    assert(hintReadingWRONG({4, 6, 5, 8}) == 1);            // hint's rule, contradicts the sample

    // n = 1: already at the end.
    both({1}, 0);
    both({1000000}, 0);
    // n = 2: one step, teleport can never beat it.
    both({1, 1}, 1);
    both({2, 4}, 1);

    // 1 is not prime, so an array of 1s has no teleports at all: the answer is n-1.
    both({1, 1, 1, 1, 1, 1}, 5);
    // A prime with no multiples anywhere else is also inert.
    both({1, 13, 1, 1, 1}, 4);
    // nums[i] prime and nums[j] == nums[i] counts: p % p == 0, so equal primes teleport to each
    // other. Here 0 -> teleport to 4 directly.
    both({3, 1, 1, 1, 3}, 1);

    // Teleporting backwards is sometimes the only good move: 0 holds 3 and jumps to index 5
    // (9 % 3 == 0), then steps *back* to index 4 which holds the prime 5, then teleports to
    // index 10 (25 % 5 == 0). Three jumps against ten for walking.
    both({3, 1, 1, 1, 5, 9, 1, 1, 1, 1, 25}, 3);

    // Two teleports can never be consecutive: landing on a value that is both prime and
    // divisible by the prime you left on forces the two primes to be equal, and that prime's
    // bucket is already spent. So a chain is always teleport, step, teleport. Forward version
    // of the case above: 0 -> 4 on the prime 3, step to 5, then 5 -> 10 on the prime 5.
    both({3, 1, 1, 1, 9, 5, 1, 1, 1, 1, 25}, 3);

    // Randomized cross-check against the definition. Small value ranges make teleports common;
    // the wider range exercises the factorization path.
    { mt19937 rng(3629);
      for (int t = 0; t < 600; ++t) {
        int n = 1 + rng() % 40;
        int hi = (t % 3 == 0) ? 12 : (t % 3 == 1) ? 60 : 1000;
        vector<int> a(n);
        for (int& x : a) x = 1 + rng() % hi;
        assert(Solution().minJumps(a) == SolutionBrute().minJumps(a));
      } }

    // Stated limits, n = 1e5. Each of these would blow up a solution that materializes the
    // teleport edges: every index is a multiple of 2 and half of them hold the prime 2, which
    // is 2.5e9 edges by the definition.
    { vector<int> a(100000, 2);
      assert(Solution().minJumps(a) == 1); }
    { vector<int> a(100000);
      for (int i = 0; i < 100000; ++i) a[i] = (i % 2) ? 4 : 2;
      assert(Solution().minJumps(a) == 1); }
    // No teleport available anywhere, so the BFS must walk 99999 steps without degrading.
    { vector<int> a(100000, 1);
      assert(Solution().minJumps(a) == 99999); }
    // Values at the top of the range, many distinct primes, max sieve size.
    { mt19937 rng(7);
      vector<int> a(100000);
      for (int& x : a) x = 1 + rng() % 1000000;
      a[0] = 999983;                                        // a prime just under the limit
      int r = Solution().minJumps(a);
      assert(r >= 1 && r <= 99999); }
    // 510510 = 2*3*5*7*11*13*17, the most distinct prime factors possible under 1e6.
    { vector<int> a(100000, 510510);
      a[1] = 17;
      assert(Solution().minJumps(a) == 2); }

    puts("minimum-jumps-to-reach-end-via-prime-teleportation: ok");
}
#endif
