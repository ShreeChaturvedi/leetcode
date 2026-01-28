// sort-the-people | LC 2418 | Easy | https://leetcode.com/problems/sort-the-people/
// Approaches: 1) index sort by height desc O(n log n)  <- primary
//             2) counting sort on height (heights are distinct, <= 1e5) O(n + H)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sort an index permutation by height descending, then gather names.
// Heights are guaranteed distinct, so the comparator is a strict weak ordering with no tie rule
// needed and the sort is effectively stable regardless. Time O(n log n), Space O(n). PRIMARY.
class Solution {
public:
    vector<string> sortPeople(vector<string>& names, vector<int>& heights) {
        int n = (int)names.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end(),
             [&](int a, int b) { return heights[a] > heights[b]; });
        vector<string> res;
        res.reserve(n);
        for (int i : idx) res.push_back(names[i]);
        return res;
    }
};

// ===== Approach 2: counting sort. 1 <= heights[i] <= 1e5 and all distinct, so a bucket array
// indexed by height holds at most one name each. Walk it downward.
// Time O(n + H) with H = 1e5, Space O(H). Beats the comparison sort only when n is near H.
class SolutionCounting {
public:
    vector<string> sortPeople(vector<string>& names, vector<int>& heights) {
        const int H = 100001;
        vector<int> at(H, -1);
        for (int i = 0; i < (int)heights.size(); ++i) at[heights[i]] = i;
        vector<string> res;
        res.reserve(names.size());
        for (int h = H - 1; h >= 1; --h)
            if (at[h] >= 0) res.push_back(names[at[h]]);
        return res;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    // sample 1
    {
        vector<string> n{"Mary", "John", "Emma"};
        vector<int> h{180, 165, 170};
        vector<string> want{"Mary", "Emma", "John"};
        assert(Solution().sortPeople(n, h) == want);
        assert(SolutionCounting().sortPeople(n, h) == want);
    }
    // sample 2: duplicate names, distinct heights
    {
        vector<string> n{"Alice", "Bob", "Bob"};
        vector<int> h{155, 185, 150};
        vector<string> want{"Bob", "Alice", "Bob"};
        assert(Solution().sortPeople(n, h) == want);
        assert(SolutionCounting().sortPeople(n, h) == want);
    }
    // n == 1, the stated lower bound
    {
        vector<string> n{"Solo"};
        vector<int> h{1};
        vector<string> want{"Solo"};
        assert(Solution().sortPeople(n, h) == want);
        assert(SolutionCounting().sortPeople(n, h) == want);
    }
    // already descending, and already ascending: both orders exercised
    {
        vector<string> n{"a", "b", "c"};
        vector<int> h{3, 2, 1};
        vector<string> want{"a", "b", "c"};
        assert(Solution().sortPeople(n, h) == want);
        vector<int> h2{1, 2, 3};
        vector<string> want2{"c", "b", "a"};
        assert(Solution().sortPeople(n, h2) == want2);
        assert(SolutionCounting().sortPeople(n, h2) == want2);
    }
    // boundary heights 1 and 1e5
    {
        vector<string> n{"lo", "hi"};
        vector<int> h{1, 100000};
        vector<string> want{"hi", "lo"};
        assert(Solution().sortPeople(n, h) == want);
        assert(SolutionCounting().sortPeople(n, h) == want);
    }
    // n at the stated limit, 1000 distinct heights; the two approaches must agree
    {
        int n = 1000;
        vector<string> names(n);
        vector<int> heights(n);
        mt19937 rng(7);
        vector<int> pool(100000);
        iota(pool.begin(), pool.end(), 1);
        shuffle(pool.begin(), pool.end(), rng);
        for (int i = 0; i < n; ++i) {
            names[i] = "p" + to_string(i);
            heights[i] = pool[i];
        }
        assert(Solution().sortPeople(names, heights) ==
               SolutionCounting().sortPeople(names, heights));
    }
    puts("sort-the-people: ok");
}
#endif
