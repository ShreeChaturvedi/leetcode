// concatenated-words | LC 472 | Hard | https://leetcode.com/problems/concatenated-words/
// Approaches: 1) sort by length, trie of the strictly shorter words, word-break DP per word.
//                O(sum |w|^2) time, O(sum |w| * 26) space  <- primary
//             2) same DP against a hash set of ALL words, with the single-piece split forbidden.
//                Needs no sort; substring hashing costs more.
//             3) greedy longest-prefix match, no backtracking. WRONG, kept because it survives both
//                official examples.
// C++ only: this is a trie plus a bitset DP, and Python/Java would say the same thing more slowly.
//
// "Comprised entirely of at least two shorter words (not necessarily distinct)". Two things hide in
// that sentence:
//   - at least TWO. Every word trivially equals itself, so a plain word-break against the full
//     dictionary marks every word as concatenated. The piece count is the whole problem.
//   - not necessarily distinct. "catsdogcats" is cats + dog + cats and "dogcatsdog" is dog + cats +
//     dog, so a solution that refuses to reuse a piece loses both of them; example 1 catches that
//     one on its own. The single-repeated-word case is the same trap in miniature: with words =
//     ["a","aa"], "aa" is a + a and must be reported.
//   - "shorter" needs no separate check. Pieces are non-empty and there are at least two of them,
//     so every piece is strictly shorter than the whole. Enforcing "at least two" and enforcing
//     "all pieces shorter" are the same constraint, which is exactly why the two approaches below
//     can implement it two different ways and agree.
//
// Bounds decide the shape: words.length <= 1e4, |words[i]| <= 30, sum |words[i]| <= 1e5. Checking
// every pair of words is 1e8 comparisons and is the thing to reject. Per word the DP is O(|w|^2)
// trie walks, and sum |w|^2 <= 30 * sum |w| = 3e6, so one word-break per word is cheap. Both
// approaches are that; the trie only removes the substring hashing from the inner loop.
//
// Sorting by length and matching a word only against the words inserted before it makes "at least
// two shorter words" true by construction: the trie never contains the word itself, so any complete
// break uses at least two pieces. Words of the SAME length already in the trie are harmless: a
// same-length piece would have to consume the entire word, and the words are unique, so it can
// never match.
//
// The empty string is excluded by the constraints (1 <= words[i].length), but LC 472's older judge
// data did contain "", and an empty word in the trie marks every position reachable and reports
// every word. The one-line length guard below is there for that.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: length sort + trie of shorter words + per-word DP. Time O(sum |w|^2). PRIMARY.
class Solution {
public:
    vector<string> findAllConcatenatedWordsInADict(vector<string>& words) {
        nxt_.clear();
        term_.clear();
        newNode();                                        // root

        vector<const string*> order;
        order.reserve(words.size());
        for (const string& w : words) order.push_back(&w);
        sort(order.begin(), order.end(),
             [](const string* a, const string* b) { return a->size() < b->size(); });

        vector<string> out;
        for (const string* w : order) {
            if (w->empty()) continue;                     // never let "" into the trie
            if (breakable(*w)) out.push_back(*w);
            insert(*w);                                   // only strictly shorter words were used above
        }
        return out;
    }

private:
    vector<array<int, 26>> nxt_;
    vector<char> term_;

    int newNode() {
        nxt_.push_back({});
        nxt_.back().fill(-1);
        term_.push_back(0);
        return (int)nxt_.size() - 1;
    }

    void insert(const string& w) {
        int cur = 0;
        for (char ch : w) {
            int k = ch - 'a';
            if (nxt_[cur][k] < 0) {
                int fresh = newNode();                    // resolve before indexing; newNode reallocates
                nxt_[cur][k] = fresh;
            }
            cur = nxt_[cur][k];
        }
        term_[cur] = 1;
    }

    // dp[i] = the prefix of length i is a concatenation of trie words. The trie holds only words
    // strictly shorter than w, so dp[n] already implies two or more pieces.
    bool breakable(const string& w) {
        int n = (int)w.size();
        vector<char> dp(n + 1, 0);
        dp[0] = 1;
        for (int i = 0; i < n; ++i) {
            if (!dp[i]) continue;
            int cur = 0;
            for (int j = i; j < n; ++j) {
                int k = w[j] - 'a';
                if (nxt_[cur][k] < 0) break;              // no dictionary word continues this way
                cur = nxt_[cur][k];
                if (term_[cur]) dp[j + 1] = 1;
            }
        }
        return dp[n] != 0;
    }
};

// ===== Approach 2: hash set of every word, single-piece split forbidden. Time O(sum |w|^2) plus
// hashing, Space O(sum |w|).
// No sorting. The dictionary contains w itself, so "at least two pieces" has to be stated directly:
// build dp over PROPER prefixes only (dp[i] for i < n, whose pieces are therefore all shorter than
// w), then accept w if some split point j in [1, n-1] has dp[j] and w[j..n) in the dictionary. That
// forbids exactly one decomposition, the trivial w = w. Kept because it is the formulation people
// reach for first and because it agrees with approach 1 for a different reason.
class SolutionWordBreakSet {
public:
    vector<string> findAllConcatenatedWordsInADict(vector<string>& words) {
        unordered_set<string> dict;
        dict.reserve(words.size() * 2);
        for (const string& w : words)
            if (!w.empty()) dict.insert(w);

        vector<string> out;
        for (const string& w : words) {
            int n = (int)w.size();
            if (n < 2) continue;                          // needs two non-empty pieces
            vector<char> dp(n, 0);                        // dp[i]: proper prefix of length i is built
            dp[0] = 1;
            for (int i = 1; i < n; ++i)
                for (int j = 0; j < i && !dp[i]; ++j)
                    if (dp[j] && dict.count(w.substr(j, i - j))) dp[i] = 1;
            for (int j = 1; j < n; ++j)
                if (dp[j] && dict.count(w.substr(j, n - j))) { out.push_back(w); break; }
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
// ===== The plausible wrong answer: at each position take the LONGEST dictionary word that matches
// and never reconsider. It gets both official examples right, because in "catsdogcats",
// "dogcatsdog" and "ratcatdogcat" the longest match is always the correct piece. It dies the moment
// a longer piece leads into a dead end that a shorter one would have avoided:
// words = ["a","aa","ab","aab"], where "aab" is a + ab but greedy takes "aa" and then chokes on "b".
class SolutionGreedyWRONG {
public:
    vector<string> findAllConcatenatedWordsInADict(vector<string>& words) {
        vector<const string*> order;
        for (const string& w : words) order.push_back(&w);
        sort(order.begin(), order.end(),
             [](const string* a, const string* b) { return a->size() < b->size(); });
        unordered_set<string> shorter;
        vector<string> out;
        for (const string* wp : order) {
            const string& w = *wp;
            size_t i = 0;
            int pieces = 0;
            bool ok = true;
            while (i < w.size()) {
                size_t bestLen = 0;
                for (size_t len = w.size() - i; len >= 1; --len)
                    if (shorter.count(w.substr(i, len))) { bestLen = len; break; }
                if (bestLen == 0) { ok = false; break; }
                i += bestLen;
                ++pieces;
            }
            if (ok && pieces >= 2) out.push_back(w);
            shorter.insert(w);
        }
        return out;
    }
};

// Independent oracle for tiny inputs: build concatenations forward out of dictionary words instead
// of scanning prefixes, and see which target words fall out. Exponential, small inputs only.
static bool oracleIsConcat(const string& target, const vector<string>& dict) {
    function<bool(size_t, int)> go = [&](size_t pos, int pieces) -> bool {
        if (pos == target.size()) return pieces >= 2;
        for (const string& d : dict) {
            if (d.empty() || d.size() > target.size() - pos) continue;
            if (target.compare(pos, d.size(), d) != 0) continue;
            if (go(pos + d.size(), pieces + 1)) return true;
        }
        return false;
    };
    return go(0, 0);
}

static vector<string> sorted(vector<string> v) {
    sort(v.begin(), v.end());
    return v;
}

static void check(vector<string> words, vector<string> want) {
    auto a = words, b = words;
    assert(sorted(Solution().findAllConcatenatedWordsInADict(a)) == sorted(want));
    assert(sorted(SolutionWordBreakSet().findAllConcatenatedWordsInADict(b)) == sorted(want));
}

int main() {
    check({"cat", "cats", "catsdogcats", "dog", "dogcatsdog", "hippopotamuses", "rat", "ratcatdogcat"},
          {"catsdogcats", "dogcatsdog", "ratcatdogcat"});              // sample 1
    check({"cat", "dog", "catdog"}, {"catdog"});                       // sample 2
    check({"cat"}, {});                                                // single word, nothing to build
    check({"a", "b", "c"}, {});                                        // no word is long enough
    check({"a", "aa"}, {"aa"});                                        // one repeated word: a + a
    check({"a", "aa", "aaa", "aaaa"}, {"aa", "aaa", "aaaa"});          // every longer run of a's
    check({"cat", "catcat"}, {"catcat"});                              // the same piece twice
    check({"a", "ab", "aab", "aa"}, {"aa", "aab"});                    // greedy's dead end
    check({"ab", "ba", "abba", "baab", "abab"},                        // pieces reused and reordered
          {"abba", "baab", "abab"});
    check({"aaaa", "aa"}, {"aaaa"});                                   // input order is not length order
    check({"", "cat", "dog", "catdog"}, {"catdog"});                   // "" must not make everything match
    check({"abc", "abcd"}, {});                                        // a prefix relation is not a break

    {   // greedy longest-match survives both official examples, then loses "aab"
        vector<string> s1{"cat", "cats", "catsdogcats", "dog", "dogcatsdog",
                          "hippopotamuses", "rat", "ratcatdogcat"};
        vector<string> s2{"cat", "dog", "catdog"};
        assert(sorted(SolutionGreedyWRONG().findAllConcatenatedWordsInADict(s1)) ==
               sorted({"catsdogcats", "dogcatsdog", "ratcatdogcat"}));
        assert(sorted(SolutionGreedyWRONG().findAllConcatenatedWordsInADict(s2)) == sorted({"catdog"}));
        vector<string> sep{"a", "aa", "ab", "aab"};
        assert(sorted(SolutionGreedyWRONG().findAllConcatenatedWordsInADict(sep)) == sorted({"aa"}));
        assert(sorted(Solution().findAllConcatenatedWordsInADict(sep)) == sorted({"aa", "aab"}));
    }

    {   // randomized cross-check of both implementations against the forward-construction oracle
        mt19937 rng(472);
        for (int trial = 0; trial < 400; ++trial) {
            int n = 1 + (int)(rng() % 8);
            set<string> uniq;
            while ((int)uniq.size() < n) {
                int len = 1 + (int)(rng() % 5);
                string s;
                for (int i = 0; i < len; ++i) s += char('a' + rng() % 3);
                uniq.insert(s);
            }
            vector<string> words(uniq.begin(), uniq.end());
            vector<string> want;
            for (const string& w : words)
                if (oracleIsConcat(w, words)) want.push_back(w);
            auto a = words, b = words;
            assert(sorted(Solution().findAllConcatenatedWordsInADict(a)) == sorted(want));
            assert(sorted(SolutionWordBreakSet().findAllConcatenatedWordsInADict(b)) == sorted(want));
        }
    }

    {   // n at the stated limit: 10000 words, sum of lengths just under 1e5. Every string of length
        // 1..3 over {a,b,c} is present, so every longer word breaks and the only words left out are
        // the three single letters.
        vector<string> words;
        set<string> seen;
        for (int len = 1; len <= 3; ++len) {
            int total = 1;
            for (int i = 0; i < len; ++i) total *= 3;
            for (int code = 0; code < total; ++code) {
                string s;
                int c = code;
                for (int i = 0; i < len; ++i) { s += char('a' + c % 3); c /= 3; }
                words.push_back(s);
                seen.insert(s);
            }
        }
        mt19937 rng(9472);
        while ((int)words.size() < 10000) {
            string s;
            for (int i = 0; i < 10; ++i) s += char('a' + rng() % 3);
            if (seen.insert(s).second) words.push_back(s);
        }
        size_t total = 0;
        for (const string& w : words) total += w.size();
        assert(words.size() == 10000 && total <= 100000);
        auto a = words;
        auto got = Solution().findAllConcatenatedWordsInADict(a);
        assert(got.size() == 10000 - 3);                   // everything but "a", "b", "c"
    }

    {   // the adversarial shape: 3000 words of length 30 that ALMOST break. Every prefix is
        // buildable from the two-letter dictionary, so the DP fills the whole table, and then the
        // final 'c' kills it. This is the case where an exponential no-memo recursion would hang.
        vector<string> words;
        for (int len = 1; len <= 3; ++len) {
            int total = 1 << len;
            for (int code = 0; code < total; ++code) {
                string s;
                for (int i = 0; i < len; ++i) s += char('a' + (code >> i & 1));
                words.push_back(s);
            }
        }
        mt19937 rng(3472);
        set<string> seen;
        while ((int)words.size() < 3014) {
            string s;
            for (int i = 0; i < 29; ++i) s += char('a' + rng() % 2);
            s += 'c';
            if (seen.insert(s).second) words.push_back(s);
        }
        auto a = words;
        auto got = Solution().findAllConcatenatedWordsInADict(a);
        // only the length-2 and length-3 {a,b} words break; the 'c'-terminated ones never do
        assert(got.size() == 4 + 8);
    }

    puts("concatenated-words: ok");
}
#endif
