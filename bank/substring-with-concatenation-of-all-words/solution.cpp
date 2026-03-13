// substring-with-concatenation-of-all-words | LC 30 | Hard
// https://leetcode.com/problems/substring-with-concatenation-of-all-words/
// Approaches: 1) sliding window per residue, O(n * wordLen)  <- primary
//             2) check every start index against a count map, O(n * numWords * wordLen)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: wordLen independent sliding windows, each advancing one WORD at a time.
// Time O(wordLen * (n / wordLen) * wordLen) = O(n * wordLen), Space O(numWords * wordLen). PRIMARY.
//
// The idea that makes this a sliding window at all: every word boundary inside a candidate substring
// sits at the same index modulo wordLen. So there are only wordLen distinct "lanes", and inside one
// lane the string is a sequence of tokens of length wordLen. That reduces the problem to "find every
// window containing exactly the multiset words", which is the standard permutation-in-string window,
// just over tokens instead of characters. Windows in different lanes never interact, hence the outer
// loop over off in [0, wordLen).
//
// Why this beats approach 2: approach 2 restarts the count map at every index and rescans numWords
// tokens, so each token of s is examined numWords times. Here each token is pushed and popped at most
// once per lane, so the whole scan is linear in the number of tokens, and only the substr hashing
// costs wordLen. With n = 1e4, numWords = 5000, wordLen = 30 that is the difference between ~1e4 * 30
// and ~1e4 * 5000 * 30.
//
// The three moves inside the lane:
//   - token not in words at all: nothing containing it can ever be an answer, so DUMP the whole window
//     and restart left after it. Shrinking one token at a time here is the classic bug: it is not
//     wrong, but it is also not what makes the window valid again, and it invites an infinite loop.
//   - token in words but now over its allowed count: shrink from the left until that specific token is
//     back within budget. This is what handles ["word","good","best","word"] in example 2, where "good"
//     appears three times in a row.
//   - window holds numWords tokens: record left, then slide one token forward. Do not clear: the next
//     answer can overlap this one, which example 3 shows with 6, 9, 12 all inside the same run.
//
// Edge cases folded in: words.size() * wordLen can exceed s.size() (numWords is up to 5000 and wordLen
// up to 30, so the concatenation can be 150000 long against s of 1e4), in which case the answer is
// empty. Duplicate words are the whole point of the count map, so a set instead of a map is wrong.
class Solution {
public:
    vector<int> findSubstring(string s, vector<string>& words) {
        vector<int> res;
        int numWords = (int)words.size();
        if (numWords == 0) return res;
        int wordLen = (int)words[0].size();
        int n = (int)s.size();
        long long total = 1LL * numWords * wordLen;
        if (total > n) return res;                       // cannot fit, and guards the loop bounds

        unordered_map<string, int> need;
        need.reserve(numWords * 2);
        for (const string &w : words) ++need[w];

        for (int off = 0; off < wordLen; ++off) {
            unordered_map<string, int> window;
            window.reserve(numWords * 2);
            int count = 0, left = off;
            for (int right = off; right + wordLen <= n; right += wordLen) {
                string tok = s.substr(right, wordLen);
                auto it = need.find(tok);
                if (it == need.end()) {                  // unusable token: drop the whole window
                    window.clear();
                    count = 0;
                    left = right + wordLen;
                    continue;
                }
                ++window[tok];
                ++count;
                while (window[tok] > it->second) {        // too many copies of tok, shrink from left
                    string out = s.substr(left, wordLen);
                    --window[out];
                    --count;
                    left += wordLen;
                }
                if (count == numWords) {
                    res.push_back(left);
                    string out = s.substr(left, wordLen); // slide forward by one word, keep the rest
                    --window[out];
                    --count;
                    left += wordLen;
                }
            }
        }
        return res;
    }
};

// ===== Approach 2: try every start index, consume numWords tokens against a copy of the count map.
// Time O(n * numWords * wordLen), Space O(numWords * wordLen). Kept because it is the derivation:
// it states the definition directly, and seeing that consecutive start indices in the same lane redo
// almost identical work is exactly what motivates approach 1. Fine for the small inputs, quadratic-ish
// on the real limits.
class SolutionBrute {
public:
    vector<int> findSubstring(string s, vector<string>& words) {
        vector<int> res;
        int numWords = (int)words.size();
        if (numWords == 0) return res;
        int wordLen = (int)words[0].size();
        int n = (int)s.size();
        long long total = 1LL * numWords * wordLen;
        if (total > n) return res;

        unordered_map<string, int> need;
        for (const string &w : words) ++need[w];

        for (int i = 0; i + (int)total <= n; ++i) {
            unordered_map<string, int> seen;
            int j = 0;
            for (; j < numWords; ++j) {
                string tok = s.substr(i + j * wordLen, wordLen);
                auto it = need.find(tok);
                if (it == need.end()) break;
                if (++seen[tok] > it->second) break;
            }
            if (j == numWords) res.push_back(i);
        }
        return res;
    }
};

#ifndef LEETCODE_SUBMIT
static vector<int> sorted(vector<int> v) {
    sort(v.begin(), v.end());
    return v;
}

int main() {
    Solution s;
    SolutionBrute sb;

    // The answer may be returned in any order, so sort both sides everywhere.

    // Sample 1.
    {
        vector<string> w{"foo", "bar"};
        assert(sorted(s.findSubstring("barfoothefoobarman", w)) == (vector<int>{0, 9}));
        assert(sorted(sb.findSubstring("barfoothefoobarman", w)) == (vector<int>{0, 9}));
    }
    // Sample 2: "good" repeated three times, and words itself contains "word" twice.
    {
        vector<string> w{"word", "good", "best", "word"};
        assert(s.findSubstring("wordgoodgoodgoodbestword", w).empty());
        assert(sb.findSubstring("wordgoodgoodgoodbestword", w).empty());
    }
    // Sample 3: overlapping answers inside one run.
    {
        vector<string> w{"bar", "foo", "the"};
        assert(sorted(s.findSubstring("barfoofoobarthefoobarman", w)) == (vector<int>{6, 9, 12}));
        assert(sorted(sb.findSubstring("barfoofoobarthefoobarman", w)) == (vector<int>{6, 9, 12}));
    }

    // words is a multiset, not a set: ["a","a"] needs two copies, so the answer is the starts of every
    // length-2 window of "aaa", namely 0 and 1. A set-based check would still say 0, 1, 2 here.
    {
        vector<string> w{"a", "a"};
        assert(sorted(s.findSubstring("aaa", w)) == (vector<int>{0, 1}));
        assert(sorted(sb.findSubstring("aaa", w)) == (vector<int>{0, 1}));
    }
    // Same string, one more copy demanded than exists.
    {
        vector<string> w{"a", "a", "a", "a"};
        assert(s.findSubstring("aaa", w).empty());
    }

    // Single word, wordLen 1: every matching character index.
    {
        vector<string> w{"a"};
        assert(sorted(s.findSubstring("abcabc", w)) == (vector<int>{0, 3}));
    }

    // The concatenation is longer than s. numWords * wordLen = 150000 vs n = 3, so the guard has to
    // fire before any indexing.
    {
        vector<string> w(5000, string(30, 'a'));
        assert(s.findSubstring("aaa", w).empty());
        assert(sb.findSubstring("aaa", w).empty());
    }

    // Exact fit: s is precisely one concatenation.
    {
        vector<string> w{"ab", "cd"};
        assert(sorted(s.findSubstring("cdab", w)) == (vector<int>{0}));
    }

    // No occurrence anywhere.
    {
        vector<string> w{"xyz"};
        assert(s.findSubstring("abcabcabc", w).empty());
    }

    // An unusable token in the middle: the lane must restart cleanly after it rather than carrying
    // stale counts. "foo" "bar" "zzz" "bar" "foo".
    {
        vector<string> w{"foo", "bar"};
        assert(sorted(s.findSubstring("foobarzzzbarfoo", w)) == (vector<int>{0, 9}));
    }

    // Answers in more than one lane at once: wordLen 2, hits at index 0 (even lane) and 3 (odd lane).
    {
        vector<string> w{"ab", "ba"};
        assert(sorted(s.findSubstring("abbaabba", w)) == (vector<int>{0, 2, 4}));
        assert(sorted(sb.findSubstring("abbaabba", w)) == (vector<int>{0, 2, 4}));
    }

    // Randomized cross-check of the window against the definitional brute force.
    {
        mt19937 rng(30);
        for (int trial = 0; trial < 3000; ++trial) {
            int wordLen = 1 + (int)(rng() % 3);
            int numWords = 1 + (int)(rng() % 4);
            int alpha = 2 + (int)(rng() % 2);            // tiny alphabet forces collisions
            vector<string> w(numWords);
            for (string &x : w) {
                x.resize(wordLen);
                for (char &c : x) c = char('a' + rng() % alpha);
            }
            int n = 1 + (int)(rng() % 20);
            string str(n, 'a');
            for (char &c : str) c = char('a' + rng() % (alpha + 1));  // sometimes an unusable letter
            assert(sorted(s.findSubstring(str, w)) == sorted(sb.findSubstring(str, w)));
        }
    }

    // Stress at the stated limits: n = 1e4, 5000 words of length 2 (total 1e4, so exactly one
    // candidate start). The brute force is left out of this one on purpose.
    {
        string str(10000, 'a');
        vector<string> w(5000, "aa");
        assert(sorted(s.findSubstring(str, w)) == (vector<int>{0}));
    }
    // Worst realistic shape for the window: n = 1e4 of one letter, wordLen 30, 100 words, so every
    // token matches and the window slides the whole way in all 30 lanes.
    {
        string str(10000, 'a');
        vector<string> w(100, string(30, 'a'));
        vector<int> got = s.findSubstring(str, w);
        assert((int)got.size() == 10000 - 3000 + 1);
    }

    puts("substring-with-concatenation-of-all-words: ok");
}
#endif
