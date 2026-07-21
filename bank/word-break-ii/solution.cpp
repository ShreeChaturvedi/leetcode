// word-break-ii | LC 140 | Hard | https://leetcode.com/problems/word-break-ii/
// Approaches: 1) reachability prefilter + backtracking  <- primary  2) memoised suffix sentences
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: LC 139 reachability first, then backtrack only through live splits.
// Time O(n^2 * L + output), Space O(n + dict + output). PRIMARY.
//
// The trap this problem exists for: plain backtracking explores every split of every prefix, and on
// s = "aaaa...ab" with dict {a, aa, aaa, ...} there are 2^(n-1) ways to chew through the a's and every
// single one dies at the trailing 'b'. n <= 20 caps that at ~524288 dead paths, small enough that the
// judge tolerates it, but it is the wrong shape and it is the whole point of the problem.
//
// The fix here is a one-line prefilter: run the LC 139 boolean DP to get can[i] = "s[i..n) is
// segmentable", then only recurse into a split point that is known to be reachable. Every path the
// backtracking then takes reaches the end, so the work is proportional to the number of sentences
// actually returned. Dead ends are pruned before recursion, not discovered by it.
//
// maxLen caps the inner loop: no dictionary word is longer than 10 characters, so the substring scan
// is bounded by that rather than by n.
class Solution {
public:
    vector<string> wordBreak(string s, vector<string>& wordDict) {
        unordered_set<string> dict(wordDict.begin(), wordDict.end());
        int maxLen = 0;
        for (const string& w : wordDict) maxLen = max(maxLen, (int)w.size());
        int n = s.size();

        // can[i] = s[i..n) can be fully segmented. can[n] = true.
        vector<char> can(n + 1, 0);
        can[n] = 1;
        for (int i = n - 1; i >= 0; --i)
            for (int len = 1; len <= maxLen && i + len <= n; ++len)
                if (can[i + len] && dict.count(s.substr(i, len))) { can[i] = 1; break; }

        vector<string> out;
        if (!can[0]) return out;                    // no sentence exists; skip the recursion entirely
        string cur;
        function<void(int)> go = [&](int i) {
            if (i == n) { out.push_back(cur); return; }
            size_t mark = cur.size();
            for (int len = 1; len <= maxLen && i + len <= n; ++len) {
                if (!can[i + len]) continue;        // the prefilter: never enter a dead branch
                string w = s.substr(i, len);
                if (!dict.count(w)) continue;
                if (mark) cur += ' ';
                cur += w;
                go(i + len);
                cur.resize(mark);                   // undo, including the space
            }
        };
        go(0);
        return out;
    }
};

// ===== Approach 2: memoise the list of sentences for each suffix. Time O(n^2 * L + output), Space
// O(output). The textbook answer, and the one the "Memoization" tag points at.
//
// memo[i] = every sentence that segments s[i..n). It is cached on i ALONE, which is only sound because
// the value does not depend on how you got to i. Caching the completed sentence (prefix included) is
// the classic wrong memo. Here the official samples already separate it, so there is no need to
// construct a case: sample 1 reconverges on index 7 ("dog") via both "cat sand" and "cats and", and
// sample 2 reconverges on index 12 ("apple") via three different prefixes. Whichever prefix arrives
// first wins and the others get its sentence back.
//
// The rebuild cost (concatenating the prefix word onto every cached suffix sentence) is why Approach 1
// is primary: it writes each output string once instead of once per level.
class SolutionMemo {
    int n, maxLen;
    unordered_set<string> dict;
    unordered_map<int, vector<string>> memo;
    const string *s;
    const vector<string>& go(int i) {
        auto it = memo.find(i);
        if (it != memo.end()) return it->second;
        vector<string> res;
        if (i == n) {
            res.push_back("");                      // exactly one way to segment the empty suffix
        } else {
            for (int len = 1; len <= maxLen && i + len <= n; ++len) {
                string w = s->substr(i, len);
                if (!dict.count(w)) continue;
                for (const string& rest : go(i + len))
                    res.push_back(rest.empty() ? w : w + " " + rest);
            }
        }
        return memo.emplace(i, move(res)).first->second;
    }
public:
    vector<string> wordBreak(string str, vector<string>& wordDict) {
        s = &str;
        n = str.size();
        dict = unordered_set<string>(wordDict.begin(), wordDict.end());
        maxLen = 0;
        for (const string& w : wordDict) maxLen = max(maxLen, (int)w.size());
        memo.clear();
        return go(0);
    }
};

// ===== Approach 3: plain backtracking, no memo, no prefilter. Time O(2^n * L). Reference only.
// Correct, and with n <= 20 it does squeak past the judge. Kept to be timed against Approach 1 on the
// all-a's-then-a-b input, where it burns 2^19 dead paths to return an empty list.
class SolutionNaive {
    void go(const string& s, int i, const unordered_set<string>& dict, string& cur, vector<string>& out) {
        if (i == (int)s.size()) { out.push_back(cur); return; }
        size_t mark = cur.size();
        for (int j = i + 1; j <= (int)s.size(); ++j) {
            string w = s.substr(i, j - i);
            if (!dict.count(w)) continue;
            if (mark) cur += ' ';
            cur += w;
            go(s, j, dict, cur, out);
            cur.resize(mark);
        }
    }
public:
    vector<string> wordBreak(string s, vector<string>& wordDict) {
        unordered_set<string> dict(wordDict.begin(), wordDict.end());
        vector<string> out;
        string cur;
        go(s, 0, dict, cur, out);
        return out;
    }
};

// ===== WRONG: memoises the FULL sentence, prefix included, keyed on the start index.
// The cache key does not determine the cached value, so the first prefix that reaches an index wins
// and every later route to that index gets that prefix's answer back. The official samples ALREADY
// separate this one (samples 1 and 2 both reconverge on an index), so no extra case is invented for
// it below; the minimal separator is noted for the record.
class SolutionWrongMemo {
    int n;
    unordered_set<string> dict;
    unordered_map<int, vector<string>> memo;        // keyed on i, but the values carry the prefix
    void go(const string& s, int i, const string& prefix, vector<string>& out) {
        if (i == n) { out.push_back(prefix); return; }
        auto it = memo.find(i);
        if (it != memo.end()) {                     // reuse whatever the FIRST caller produced here
            for (const string& v : it->second) out.push_back(v);
            return;
        }
        vector<string> mine;
        for (int j = i + 1; j <= n; ++j) {
            string w = s.substr(i, j - i);
            if (!dict.count(w)) continue;
            go(s, j, prefix.empty() ? w : prefix + " " + w, mine);
        }
        memo[i] = mine;
        for (const string& v : mine) out.push_back(v);
    }
public:
    vector<string> wordBreak(string s, vector<string>& wordDict) {
        n = s.size();
        dict = unordered_set<string>(wordDict.begin(), wordDict.end());
        memo.clear();
        vector<string> out;
        go(s, 0, "", out);
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static vector<string> sorted(vector<string> v) { sort(v.begin(), v.end()); return v; }

static vector<string> run(string s, vector<string> dict) {
    return sorted(Solution().wordBreak(s, dict));
}

int main() {
    // Sample 1. Order is unspecified, so both sides get sorted.
    assert((run("catsanddog", {"cat","cats","and","sand","dog"})
            == sorted({"cats and dog", "cat sand dog"})));
    // Sample 2: three sentences, and the same word reused.
    assert((run("pineapplepenapple", {"apple","pen","applepen","pine","pineapple"})
            == sorted({"pine apple pen apple", "pineapple pen apple", "pine applepen apple"})));
    // Sample 3: no segmentation at all.
    assert(run("catsandog", {"cats","dog","sand","and","cat"}).empty());

    // Single character, in and out of the dictionary.
    assert((run("a", {"a"}) == vector<string>{"a"}));
    assert(run("a", {"b"}).empty());
    // The whole string is one dictionary word, and also splits: both sentences come back.
    assert((run("ab", {"a","b","ab"}) == sorted({"a b", "ab"})));
    // Dictionary words that never appear.
    assert(run("abcd", {"xy","zw"}).empty());
    // A dictionary word longer than s must not read past the end.
    assert((run("ab", {"ab","abcdefghij"}) == vector<string>{"ab"}));

    // The WRONG memo class (prefix-carrying cache keyed on the index) needs no constructed separator:
    // both official samples already catch it, because both reconverge on an index reached by more than
    // one prefix. Sample 1 reconverges on index 7 ("dog") via "cat sand" and "cats and"; sample 2
    // reconverges on index 12 ("apple") via three prefixes. The wrong version returns the first
    // arriving prefix's sentence once per route instead of the distinct sentences.
    {
        vector<string> d1{"cat","cats","and","sand","dog"};
        auto want1 = sorted({"cats and dog", "cat sand dog"});
        assert(sorted(Solution().wordBreak("catsanddog", d1)) == want1);
        auto bad1 = sorted(SolutionWrongMemo().wordBreak("catsanddog", d1));
        assert(bad1.size() == 2 && bad1[0] == bad1[1]);       // the same sentence twice
        assert(bad1 != want1);

        string s = "pineapplepenapple";
        vector<string> d{"apple","pen","applepen","pine","pineapple"};
        auto want = sorted({"pine apple pen apple", "pineapple pen apple", "pine applepen apple"});
        assert(sorted(Solution().wordBreak(s, d)) == want);
        assert(sorted(SolutionMemo().wordBreak(s, d)) == want);
        auto bad = sorted(SolutionWrongMemo().wordBreak(s, d));
        assert(bad != want);
        assert(bad.size() == 3 && bad[0] == bad[1] && bad[1] == bad[2]);   // one sentence, three times

        // Sample 3 does not catch it: with no sentence at all, every route dies and the answer is
        // empty either way. The minimal separator over any alphabet is "aab" with {"a","aa","b"},
        // where index 2 is reached by both "a a" and "aa".
        vector<string> d3{"cats","dog","sand","and","cat"};
        assert(SolutionWrongMemo().wordBreak("catsandog", d3).empty());
        vector<string> dm{"a","aa","b"};
        assert((run("aab", dm) == sorted({"a a b", "aa b"})));
        auto badm = sorted(SolutionWrongMemo().wordBreak("aab", dm));
        assert((badm == vector<string>{"a a b", "a a b"}));
    }

    // The three correct implementations must agree on random small inputs.
    {
        mt19937 rng(140);
        for (int trial = 0; trial < 300; ++trial) {
            int n = 1 + rng() % 10;
            string s;
            for (int i = 0; i < n; ++i) s += char('a' + rng() % 3);
            vector<string> d;
            for (int a = 0; a < n; ++a)
                for (int len = 1; len <= 3 && a + len <= n; ++len)
                    if (rng() % 3 == 0) d.push_back(s.substr(a, len));
            sort(d.begin(), d.end());
            d.erase(unique(d.begin(), d.end()), d.end());
            if (d.empty()) continue;
            auto want = sorted(Solution().wordBreak(s, d));
            assert(sorted(SolutionMemo().wordBreak(s, d)) == want);
            assert(sorted(SolutionNaive().wordBreak(s, d)) == want);
        }
    }

    // The blow-up case the prefilter exists for: 19 a's then a 'b', with a dictionary of a-runs.
    // There are 2^18 ways to chew through the a's and every one of them dies on the 'b'. Approach 1
    // sees can[0] == false and returns without a single recursive call; the naive version walks all
    // of them. Both answer [], but time them to make the difference visible.
    {
        string s(19, 'a');
        s += 'b';
        vector<string> d{"a","aa","aaa","aaaa","aaaaa"};
        auto t0 = chrono::steady_clock::now();
        assert(Solution().wordBreak(s, d).empty());
        auto t1 = chrono::steady_clock::now();
        assert(SolutionNaive().wordBreak(s, d).empty());
        auto t2 = chrono::steady_clock::now();
        auto fast = chrono::duration_cast<chrono::microseconds>(t1 - t0).count();
        auto slow = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
        assert(slow > fast * 10);                  // orders of magnitude, not a constant factor
        assert(SolutionMemo().wordBreak(s, d).empty());
    }

    // s at the stated length limit (20) with a dictionary that segments it many ways: 20 a's with
    // words "a" and "aa" gives Fibonacci-many sentences (F(21) = 10946). Every sentence must be
    // distinct and must join back to s with the spaces removed.
    {
        string s(20, 'a');
        vector<string> d{"a","aa"};
        auto got = Solution().wordBreak(s, d);
        assert(got.size() == 10946);
        assert(sorted(got) == sorted(SolutionMemo().wordBreak(s, d)));
        set<string> uniq(got.begin(), got.end());
        assert(uniq.size() == got.size());
        for (const string& sentence : got) {
            string joined;
            for (char c : sentence) if (c != ' ') joined += c;
            assert(joined == s);
        }
    }

    // Dictionary at the stated size limit (1000 unique words), only a few of which are usable.
    {
        vector<string> d{"cat","cats","and","sand","dog"};
        mt19937 rng(9);
        set<string> extra;
        while ((int)d.size() + (int)extra.size() < 1000) {
            string w;
            int len = 1 + rng() % 10;
            // u..z only: none of these letters occurs in "catsanddog", so no filler word can ever
            // match. Using p..z would silently admit "s" and "t" and add a third sentence.
            for (int i = 0; i < len; ++i) w += char('u' + rng() % 6);
            extra.insert(w);
        }
        d.insert(d.end(), extra.begin(), extra.end());
        assert(d.size() == 1000);
        assert(sorted(Solution().wordBreak("catsanddog", d))
               == sorted({"cats and dog", "cat sand dog"}));
    }

    puts("word-break-ii: ok");
}
#endif
