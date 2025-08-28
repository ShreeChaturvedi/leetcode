// task-scheduler | LC 621 | Medium | https://leetcode.com/problems/task-scheduler/
// Approaches: 1) greedy counting formula O(n)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: counting formula. Time O(n), Space O(1) (26 counters). PRIMARY.
// Lay the most frequent task out first: it makes maxCount - 1 gaps of width n + 1, and every task
// tied for that count adds one slot to the final block, giving (maxCount - 1) * (n + 1) + tiedCount.
// The remaining tasks fill the idle slots; if they run out of room they extend the schedule with no
// idling at all, and the answer is simply tasks.size(). Taking the max of the two covers both.
class Solution {
public:
    int leastInterval(vector<char>& tasks, int n) {
        array<int, 26> cnt{};
        for (char c : tasks) ++cnt[c - 'A'];
        int maxCount = *max_element(cnt.begin(), cnt.end());
        int tied = (int)count(cnt.begin(), cnt.end(), maxCount);
        return max((int)tasks.size(), (maxCount - 1) * (n + 1) + tied);
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {                                                     // sample 1: A B idle A B idle A B
        vector<char> t{'A', 'A', 'A', 'B', 'B', 'B'};
        assert(Solution().leastInterval(t, 2) == 8);
        assert(Solution().leastInterval(t, 0) == 6);      // sample 2: no cooldown, no idling
        assert(Solution().leastInterval(t, 3) == 10);     // sample 3: wider cooldown
    }
    {                                                     // enough distinct tasks to fill every gap
        vector<char> t{'A', 'A', 'A', 'A', 'A', 'A', 'B', 'C', 'D', 'E', 'F', 'G'};
        assert(Solution().leastInterval(t, 2) == 16);
    }
    {                                                     // ties at the max: A and B both appear twice
        vector<char> t{'A', 'C', 'A', 'B', 'D', 'B'};
        assert(Solution().leastInterval(t, 1) == 6);
    }
    {                                                     // single task
        vector<char> t{'A'};
        assert(Solution().leastInterval(t, 100) == 1);
    }
    {                                                     // one task repeated, cooldown dominates
        vector<char> t(5, 'A');
        assert(Solution().leastInterval(t, 100) == 4 * 101 + 1);
    }
    {                                                     // 26 distinct tasks, never any wait
        vector<char> t;
        for (int i = 0; i < 26; ++i) t.push_back('A' + i);
        assert(Solution().leastInterval(t, 25) == 26);
    }
    {                                                     // large: 10^4 tasks at the stated limit
        vector<char> t;
        for (int i = 0; i < 10000; ++i) t.push_back('A' + i % 26);
        // 10000 = 384*26 + 16, so 16 letters appear 385 times and n = 25 is exactly filled: no idling
        assert(Solution().leastInterval(t, 25) == 10000);
        // same tasks, cooldown wider than the 26 distinct letters: idling dominates
        assert(Solution().leastInterval(t, 100) == 384 * 101 + 16);
        vector<char> u(10000, 'A');                       // worst case: one letter, n at its 100 limit
        assert(Solution().leastInterval(u, 100) == 9999 * 101 + 1);
    }
    puts("task-scheduler: ok");
}
#endif
