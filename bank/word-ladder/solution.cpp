// word-ladder | LC 127 | Hard | https://leetcode.com/problems/word-ladder/
// Approaches: 1) BFS over 26*L single-char mutations  <- primary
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

#ifndef LEETCODE_SUBMIT
int main() {
    {   // sample 1: hit -> hot -> dot -> dog -> cog
        vector<string> wl{"hot","dot","dog","lot","log","cog"};
        assert(Solution().ladderLength("hit", "cog", wl) == 5);
    }
    {   // sample 2: endWord not in the list
        vector<string> wl{"hot","dot","dog","lot","log"};
        assert(Solution().ladderLength("hit", "cog", wl) == 0);
    }
    {   // adjacent in one step
        vector<string> wl{"a","b","c"};
        assert(Solution().ladderLength("a", "c", wl) == 2);
    }
    {   // reachable only through a word that is not in the list
        vector<string> wl{"hot","dog"};
        assert(Solution().ladderLength("hot", "dog", wl) == 0);
    }
    {   // beginWord sitting in the list must not cost an extra step
        vector<string> wl{"hot","dot","dog","lot","log","cog","hit"};
        assert(Solution().ladderLength("hit", "cog", wl) == 5);
    }
    {   // stress: every 3-letter word over a..j (1000 words), aaa -> jjj is 3 mutations
        vector<string> wl;
        for (char a = 'a'; a <= 'j'; ++a)
            for (char b = 'a'; b <= 'j'; ++b)
                for (char c = 'a'; c <= 'j'; ++c) wl.push_back({a, b, c});
        assert(Solution().ladderLength("aaa", "jjj", wl) == 4);
    }
    puts("word-ladder: ok");
}
#endif
