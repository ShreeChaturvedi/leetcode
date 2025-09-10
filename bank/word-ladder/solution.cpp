// word-ladder | LC 127 | Hard | https://leetcode.com/problems/word-ladder/
// Approaches: 1) BFS over 26*L single-char mutations  <- primary  2) bidirectional BFS
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: BFS on the implicit graph. Time O(N * L * 26), Space O(N * L). PRIMARY.
// Do NOT build the adjacency list by comparing every pair of words (O(N^2 * L), 25M char compares at
// N = 5000). Generate neighbours instead: mutate each of the L positions to each of 26 letters and
// look the result up in the dictionary. Erasing on visit doubles as the visited set.
class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> dict(wordList.begin(), wordList.end());
        if (!dict.count(endWord)) return 0;          // endWord must be in the list or no ladder exists
        dict.erase(beginWord);

        queue<string> q;
        q.push(beginWord);
        for (int len = 1; !q.empty(); ++len) {       // one iteration per BFS layer
            for (int sz = q.size(); sz > 0; --sz) {
                string w = q.front(); q.pop();
                if (w == endWord) return len;
                for (char& c : w) {
                    char old = c;
                    for (char x = 'a'; x <= 'z'; ++x) {
                        if (x == old) continue;
                        c = x;
                        if (dict.erase(w)) q.push(w);   // erase == "not visited yet", atomically
                    }
                    c = old;                            // restore before moving to the next position
                }
            }
        }
        return 0;
    }
};

// ===== Approach 2: bidirectional BFS. Same O(N * L * 26) bound, far smaller constant.
// The frontier grows like b^d from one end; searching from both ends and meeting in the middle turns
// b^d into 2 * b^(d/2). Always expand the SMALLER frontier, which is what keeps the halves balanced.
// The answer is len + 1 the moment an expansion lands on a word in the opposite frontier.
class SolutionBidir {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> dict(wordList.begin(), wordList.end());
        if (!dict.count(endWord)) return 0;
        dict.erase(beginWord);
        dict.erase(endWord);

        unordered_set<string> head{beginWord}, tail{endWord};
        for (int len = 1; !head.empty() && !tail.empty(); ++len) {
            if (head.size() > tail.size()) swap(head, tail);   // expand the cheaper side
            unordered_set<string> next;
            for (string w : head) {
                for (char& c : w) {
                    char old = c;
                    for (char x = 'a'; x <= 'z'; ++x) {
                        if (x == old) continue;
                        c = x;
                        if (tail.count(w)) return len + 1;      // the two searches touched
                        if (dict.erase(w)) next.insert(w);
                    }
                    c = old;
                }
            }
            head = move(next);
        }
        return 0;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<string> wl, string b, string e, int want) {
    assert(Solution().ladderLength(b, e, wl) == want);
    assert(SolutionBidir().ladderLength(b, e, wl) == want);
}

int main() {
    check({"hot","dot","dog","lot","log","cog"}, "hit", "cog", 5);   // sample 1: hit hot dot dog cog
    check({"hot","dot","dog","lot","log"}, "hit", "cog", 0);         // sample 2: endWord not in the list
    check({"a","b","c"}, "a", "c", 2);                               // adjacent in one step
    check({"hot","dog"}, "hot", "dog", 0);                           // the bridging word is missing
    check({"hot","dot","dog","lot","log","cog","hit"}, "hit", "cog", 5);  // beginWord in the list, no extra step
    {   // stress: every 3-letter word over a..j (1000 words), aaa -> jjj is 3 mutations
        vector<string> wl;
        for (char a = 'a'; a <= 'j'; ++a)
            for (char b = 'a'; b <= 'j'; ++b)
                for (char c = 'a'; c <= 'j'; ++c) wl.push_back({a, b, c});
        check(wl, "aaa", "jjj", 4);
    }
    {   // randomized: bidirectional BFS must agree with plain BFS, including on the 0 cases
        mt19937 rng(3);
        for (int t = 0; t < 300; ++t) {
            vector<string> all;
            for (char a = 'a'; a <= 'c'; ++a)
                for (char b = 'a'; b <= 'c'; ++b)
                    for (char c = 'a'; c <= 'c'; ++c)
                        for (char d = 'a'; d <= 'c'; ++d) all.push_back({a, b, c, d});
            vector<string> wl;
            for (const string& w : all) if (rng() % 3) wl.push_back(w);
            if (wl.empty()) continue;
            string beg = all[rng() % all.size()], end = wl[rng() % wl.size()];
            if (beg == end) continue;
            vector<string> copy = wl;
            assert(Solution().ladderLength(beg, end, wl) == SolutionBidir().ladderLength(beg, end, copy));
        }
    }
    puts("word-ladder: ok");
}
#endif
