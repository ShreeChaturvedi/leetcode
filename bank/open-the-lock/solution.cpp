// open-the-lock | LC 752 | Medium | https://leetcode.com/problems/open-the-lock/
// Approaches: 1) BFS over the 10000 states, codes packed into ints O(10^4 * 8)  <- primary
//             2) bidirectional BFS on strings, same answer with a smaller frontier
// C++ only: nothing here needs a second language.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: plain BFS from "0000". Time O(10^4 * 8), Space O(10^4). PRIMARY.
// The state space is fixed at 10000 codes; each has 8 neighbours (4 wheels, up or down, wrapping).
// Every move costs 1, so BFS layer count is the answer.
// The two orderings that matter at the start state, and they are easy to get backwards:
//   - "0000" being a deadend means the lock is stuck before any move, so return -1 even though the
//     target might otherwise be reachable. Check this BEFORE anything else.
//   - target == "0000" with "0000" not dead is 0 moves, not 1 and not a BFS run.
// The statement guarantees target is not in deadends, so no check is needed for that end; the code
// still never expands a dead node, which covers it anyway.
class Solution {
public:
    int openLock(vector<string>& deadends, string target) {
        vector<char> blocked(10000, 0);
        for (const string& d : deadends) blocked[code(d)] = 1;
        int start = 0, goal = code(target);
        if (blocked[start]) return -1;             // stuck before the first turn
        if (start == goal) return 0;               // already open
        vector<int> dist(10000, -1);
        dist[start] = 0;
        queue<int> q;
        q.push(start);
        while (!q.empty()) {
            int cur = q.front(); q.pop();
            int place = 1;
            for (int w = 0; w < 4; ++w, place *= 10) {
                int digit = (cur / place) % 10;
                for (int delta : {1, 9}) {         // +1 and -1 mod 10, as an addition either way
                    int nxt = cur - digit * place + ((digit + delta) % 10) * place;
                    if (blocked[nxt] || dist[nxt] != -1) continue;
                    dist[nxt] = dist[cur] + 1;
                    if (nxt == goal) return dist[nxt];
                    q.push(nxt);
                }
            }
        }
        return -1;
    }
private:
    static int code(const string& s) {
        return (s[0] - '0') * 1000 + (s[1] - '0') * 100 + (s[2] - '0') * 10 + (s[3] - '0');
    }
};

// ===== Approach 2: bidirectional BFS. Time O(10^4 * 8) worst case, Space O(10^4).
// Expand from whichever frontier is smaller and stop when the frontiers touch. The graph is
// undirected and every edge costs 1, so meeting at depth a from one side and b from the other means
// a + b moves. Same worst case, but on a reachable target it touches far fewer states, since the
// two balls of radius d/2 are much smaller than one ball of radius d. The same start-is-dead check
// comes first; here a dead target must be rejected explicitly too, because this search expands the
// target's side and would otherwise start from a state the lock can never display.
class SolutionBidirectional {
public:
    int openLock(vector<string>& deadends, string target) {
        unordered_set<string> dead(deadends.begin(), deadends.end());
        string start = "0000";
        if (dead.count(start) || dead.count(target)) return -1;
        if (start == target) return 0;
        unordered_set<string> a{start}, b{target}, seen{start, target};
        int steps = 0;
        while (!a.empty() && !b.empty()) {
            if (a.size() > b.size()) swap(a, b);   // always expand the smaller frontier
            unordered_set<string> nxt;
            ++steps;
            for (string cur : a) {
                for (int w = 0; w < 4; ++w) {
                    char keep = cur[w];
                    for (int delta : {1, 9}) {
                        cur[w] = char('0' + (keep - '0' + delta) % 10);
                        if (b.count(cur)) return steps;
                        if (!dead.count(cur) && !seen.count(cur)) { seen.insert(cur); nxt.insert(cur); }
                    }
                    cur[w] = keep;
                }
            }
            a = move(nxt);
        }
        return -1;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<string> dead, string target, int want) {
    vector<string> copy = dead;
    assert(Solution().openLock(dead, target) == want);
    assert(SolutionBidirectional().openLock(copy, target) == want);
}

int main() {
    check({"0201", "0101", "0102", "1212", "2002"}, "0202", 6);      // sample 1
    check({"8888"}, "0009", 1);                                      // sample 2: one wheel backwards
    check({"8887", "8889", "8878", "8898", "8788", "8988", "7888", "9888"}, "8888", -1);  // sample 3
    check({"8888"}, "0000", 0);                                      // already at the target
    check({"0000"}, "0202", -1);                                     // stuck before the first turn
    check({"0000", "1111"}, "9999", -1);                             // dead start beats reachability
    check({"1111"}, "9999", 4);                                      // four wheels, one turn down each
    check({"1111"}, "5555", 20);                                     // the diameter: 5 turns * 4 wheels
    check({"0001"}, "0002", 4);   // two wheels apart but 0001 is dead, so 0000-0100-0101-0102-0002
    check({"9999"}, "0009", 1);
    {   // a full ring of deadends around the target: unreachable even though nothing else is dead
        vector<string> dead;
        string t = "5555";
        for (int w = 0; w < 4; ++w)
            for (int delta : {1, 9}) {
                string s = t;
                s[w] = char('0' + (s[w] - '0' + delta) % 10);
                dead.push_back(s);
            }
        check(dead, t, -1);
    }
    {   // every state dead except the ones on a single path 0000 -> 0001 -> ... -> 0009
        vector<string> dead;
        for (int c = 0; c < 10000; ++c) {
            char buf[5];
            snprintf(buf, sizeof buf, "%04d", c);
            string s(buf);
            if (s.substr(0, 3) == "000") continue;
            dead.push_back(s);
        }
        check(dead, "0009", 1);                                      // still one turn: 0 -> 9 wraps
        check(dead, "0005", 5);
    }
    {   // 500 random deadends at the stated limit, cross-checked between the two searches
        mt19937 rng(752);
        for (int trial = 0; trial < 40; ++trial) {
            unordered_set<string> pick;
            while ((int)pick.size() < 500) {
                char buf[5];
                snprintf(buf, sizeof buf, "%04d", (int)(rng() % 10000));
                pick.insert(string(buf));
            }
            char tb[5];
            snprintf(tb, sizeof tb, "%04d", (int)(rng() % 10000));
            string target(tb);
            if (pick.count(target)) continue;                        // the statement forbids this
            vector<string> dead(pick.begin(), pick.end()), copy = dead;
            assert(Solution().openLock(dead, target) ==
                   SolutionBidirectional().openLock(copy, target));
        }
    }
    puts("open-the-lock: ok");
}
#endif
