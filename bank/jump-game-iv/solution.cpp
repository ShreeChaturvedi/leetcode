// jump-game-iv | LC 1345 | Hard | https://leetcode.com/problems/jump-game-iv/
// Approaches: 1) plain BFS over indices with a value -> indices map, each bucket expanded once.
//                O(n) <- primary
//             2) bidirectional BFS from both ends over the same edge model
//
// Every edge has weight 1, so this is BFS, not DP. The trap is the value edges: index i is joined
// to every j with arr[i] == arr[j], so 5*10^4 equal values give 2.5*10^9 edges and a literal BFS
// rescans the same bucket once per index in it. A bucket is only ever useful the first time it is
// opened: after that every index in it is already enqueued at a distance no larger. Erase the
// bucket right after expanding it and the total work becomes O(n), because across the whole run
// each bucket is scanned once.
//
// The i-1 edge is not redundant. On [5,5,7,9,5,7,7,9] the only 3-step route is 0 -> 4 by value,
// 4 -> 3 backwards, 3 -> 7 by value; forbid the step back and the answer becomes 4.
//
// arr.length == 1 means the start is already the last index, so the answer is 0 and the search
// must not run at all.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: BFS, each value bucket expanded once. Time O(n), Space O(n). PRIMARY.
class Solution {
public:
    int minJumps(vector<int>& arr) {
        int n = (int)arr.size();
        if (n <= 1) return 0;
        unordered_map<int, vector<int>> same;
        same.reserve(n * 2);
        for (int i = 0; i < n; ++i) same[arr[i]].push_back(i);

        vector<char> seen(n, 0);
        deque<int> q{0};
        seen[0] = 1;
        for (int steps = 0;; ++steps) {
            for (int sz = (int)q.size(); sz > 0; --sz) {
                int i = q.front();
                q.pop_front();
                if (i == n - 1) return steps;
                auto it = same.find(arr[i]);
                if (it != same.end()) {
                    for (int j : it->second) if (!seen[j]) { seen[j] = 1; q.push_back(j); }
                    same.erase(it);                        // this bucket can never help again
                }
                if (i + 1 < n && !seen[i + 1]) { seen[i + 1] = 1; q.push_back(i + 1); }
                if (i - 1 >= 0 && !seen[i - 1]) { seen[i - 1] = 1; q.push_back(i - 1); }
            }
        }
    }
};

// ===== Approach 2: bidirectional BFS. Time O(n), Space O(n).
// Expand one whole layer from whichever side has the smaller frontier; the answer is the total
// number of layers expanded when a newly generated node is already visited by the other side.
// A value bucket is retired per side, not globally: the far side has not used it yet.
class SolutionBidirectional {
public:
    int minJumps(vector<int>& arr) {
        int n = (int)arr.size();
        if (n <= 1) return 0;
        unordered_map<int, vector<int>> same;
        same.reserve(n * 2);
        for (int i = 0; i < n; ++i) same[arr[i]].push_back(i);

        vector<char> visA(n, 0), visB(n, 0);
        unordered_set<int> fa{0}, fb{n - 1}, usedA, usedB;
        visA[0] = 1;
        visB[n - 1] = 1;
        int steps = 0;
        while (!fa.empty() && !fb.empty()) {
            bool sideA = fa.size() <= fb.size();
            unordered_set<int>& cur = sideA ? fa : fb;
            vector<char>& mine = sideA ? visA : visB;
            vector<char>& other = sideA ? visB : visA;
            unordered_set<int>& used = sideA ? usedA : usedB;
            ++steps;
            unordered_set<int> next;
            for (int i : cur) {
                auto push = [&](int j) -> bool {
                    if (other[j]) return true;             // the far side already owns j
                    if (!mine[j]) { mine[j] = 1; next.insert(j); }
                    return false;
                };
                if (i + 1 < n && push(i + 1)) return steps;
                if (i - 1 >= 0 && push(i - 1)) return steps;
                if (!used.count(arr[i])) {
                    used.insert(arr[i]);
                    for (int j : same[arr[i]]) if (j != i && push(j)) return steps;
                }
            }
            cur.swap(next);
        }
        return -1;                                          // unreachable: the array is connected
    }
};

#ifndef LEETCODE_SUBMIT
// O(n^2) BFS oracle: builds every value edge explicitly, no bucket pruning. Tiny arrays only.
static int brute(vector<int> arr) {
    int n = (int)arr.size();
    vector<int> dist(n, -1);
    deque<int> q{0};
    dist[0] = 0;
    while (!q.empty()) {
        int i = q.front();
        q.pop_front();
        vector<int> nbr;
        if (i + 1 < n) nbr.push_back(i + 1);
        if (i - 1 >= 0) nbr.push_back(i - 1);
        for (int j = 0; j < n; ++j) if (j != i && arr[j] == arr[i]) nbr.push_back(j);
        for (int j : nbr) if (dist[j] < 0) { dist[j] = dist[i] + 1; q.push_back(j); }
    }
    return dist[n - 1];
}

int main() {
    {  // the three samples
        vector<int> a{100, -23, -23, 404, 100, 23, 23, 23, 3, 404};
        assert(Solution().minJumps(a) == 3);
        assert(SolutionBidirectional().minJumps(a) == 3);
        vector<int> b{7};
        assert(Solution().minJumps(b) == 0);                // already at the last index
        assert(SolutionBidirectional().minJumps(b) == 0);
        vector<int> c{7, 6, 9, 6, 9, 6, 9, 7};
        assert(Solution().minJumps(c) == 1);
        assert(SolutionBidirectional().minJumps(c) == 1);
    }
    {  // two elements, and all-equal, where the value bucket is the entire array
        vector<int> two{1, 2};
        assert(Solution().minJumps(two) == 1);
        vector<int> allsame(50000, 5);
        assert(Solution().minJumps(allsame) == 1);          // one value edge straight to the end
        assert(SolutionBidirectional().minJumps(allsame) == 1);
    }
    {  // all distinct: no value edge exists, so it degenerates to n-1 single steps
        vector<int> inc(2000);
        iota(inc.begin(), inc.end(), 0);
        assert(Solution().minJumps(inc) == 1999);
        assert(SolutionBidirectional().minJumps(inc) == 1999);
    }
    {  // moving backwards is mandatory: 0 -> 4 by value, 4 -> 3 backwards, 3 -> 7 by value.
        // Drop the i-1 edge and the best route costs 4.
        vector<int> back{5, 5, 7, 9, 5, 7, 7, 9};
        assert(brute(back) == 3);
        assert(Solution().minJumps(back) == 3);
        assert(SolutionBidirectional().minJumps(back) == 3);
    }
    {  // the first and last elements share a value: one jump regardless of everything between
        vector<int> ends{-100000000, 5, 100000000, 5, -100000000};   // stated value extremes
        assert(Solution().minJumps(ends) == 1);
        assert(SolutionBidirectional().minJumps(ends) == 1);
    }
    {  // random arrays over a tiny value alphabet against the explicit-edge oracle
        mt19937 rng(1345);
        for (int t = 0; t < 500; ++t) {
            int n = (int)(rng() % 30) + 1;
            int vals = (int)(rng() % 5) + 1;
            vector<int> v(n);
            for (int& x : v) x = (int)(rng() % vals) - 2;
            int want = brute(v);
            assert(Solution().minJumps(v) == want);
            assert(SolutionBidirectional().minJumps(v) == want);
        }
    }
    {  // n at the stated limit with heavy duplication: 5*10^4 indices over 3 values is ~8*10^8
        // bucket walks for a BFS that does not retire buckets.
        int n = 50000;
        vector<int> v(n);
        for (int i = 0; i < n; ++i) v[i] = (i % 3) - 1;
        v[n - 1] = 100000000;                               // unique, so the end needs a real step
        assert(Solution().minJumps(v) == 2);                // 0 -> 49998 by value, then one right
        assert(SolutionBidirectional().minJumps(v) == 2);
    }
    {  // n at the limit with every value distinct: the queue holds the whole array, answer n-1
        int n = 50000;
        vector<int> v(n);
        iota(v.begin(), v.end(), -100000000);
        assert(Solution().minJumps(v) == n - 1);
    }
    puts("jump-game-iv: ok");
}
#endif
