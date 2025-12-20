// find-common-characters | LC 1002 | Easy | https://leetcode.com/problems/find-common-characters/
// Approaches: 1) running elementwise min of 26-slot frequency vectors O(total chars) <- primary
//             2) repeated multiset intersection over strings, same idea spelled out with maps
// "Including duplicates" is the whole problem: the answer count for letter c is the MINIMUM of its
// count over all words, not 1 per word that contains it. A set intersection gets "cool","lock","cook"
// right by luck and gets "bella","label","roller" wrong (it drops the second 'l').
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: 26-slot counts, folded with min. Time O(sum |words[i]|), Space O(1). PRIMARY.
class Solution {
public:
    vector<string> commonChars(vector<string>& words) {
        array<int, 26> common{};
        common.fill(INT_MAX);
        for (const string& w : words) {
            array<int, 26> cnt{};
            for (char c : w) ++cnt[c - 'a'];
            for (int i = 0; i < 26; ++i) common[i] = min(common[i], cnt[i]);
        }
        vector<string> res;
        for (int i = 0; i < 26; ++i)
            for (int k = 0; k < common[i]; ++k) res.push_back(string(1, 'a' + i));
        return res;
    }
};

// ===== Approach 2: keep a multiset and intersect it with each word. Time O(sum |words[i]| log 26).
// Same algorithm wearing a map; kept because the "intersect the multisets" phrasing is the one that
// makes the duplicate rule obvious.
class SolutionMultiset {
public:
    vector<string> commonChars(vector<string>& words) {
        multiset<char> common(words[0].begin(), words[0].end());
        for (size_t i = 1; i < words.size() && !common.empty(); ++i) {
            multiset<char> pool(words[i].begin(), words[i].end()), next;
            for (char c : common) {
                auto it = pool.find(c);
                if (it != pool.end()) { pool.erase(it); next.insert(c); }
            }
            common.swap(next);
        }
        vector<string> res;
        for (char c : common) res.push_back(string(1, c));
        return res;
    }
};

#ifndef LEETCODE_SUBMIT
static vector<string> sorted(vector<string> v) { sort(v.begin(), v.end()); return v; }

int main() {
    {   // sample 1: 'l' appears twice in every word, so it appears twice in the answer
        vector<string> w{"bella", "label", "roller"};
        assert(sorted(Solution().commonChars(w)) == (vector<string>{"e", "l", "l"}));
        assert(sorted(SolutionMultiset().commonChars(w)) == (vector<string>{"e", "l", "l"}));
    }
    {   // sample 2
        vector<string> w{"cool", "lock", "cook"};
        assert(sorted(Solution().commonChars(w)) == (vector<string>{"c", "o"}));
        assert(sorted(SolutionMultiset().commonChars(w)) == (vector<string>{"c", "o"}));
    }
    {   // single word: every character survives, duplicates included
        vector<string> w{"aab"};
        assert(sorted(Solution().commonChars(w)) == (vector<string>{"a", "a", "b"}));
    }
    {   // no common letter at all
        vector<string> w{"abc", "def"};
        assert(Solution().commonChars(w).empty());
    }
    {   // duplicate counts must be clamped by the stingiest word, not summed
        vector<string> w{"aaa", "aa", "aaaa"};
        assert(sorted(Solution().commonChars(w)) == (vector<string>{"a", "a"}));
    }
    {   // stated limits: 100 words of 100 chars each
        vector<string> w(100, string(100, 'z'));
        w[57] = string(99, 'z') + "y";                     // one word one 'z' short
        vector<string> got = Solution().commonChars(w);
        assert(got.size() == 99 && got[0] == "z");
    }
    {   // random cross-check of the two approaches
        mt19937 rng(1002);
        for (int t = 0; t < 300; ++t) {
            int n = 1 + rng() % 5;
            vector<string> w(n);
            for (string& s : w) {
                int len = 1 + rng() % 8;
                for (int i = 0; i < len; ++i) s += char('a' + rng() % 4);
            }
            assert(sorted(Solution().commonChars(w)) == sorted(SolutionMultiset().commonChars(w)));
        }
    }
    puts("find-common-characters: ok");
}
#endif
