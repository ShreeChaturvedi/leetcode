// word-pattern | LC 290 | Easy | https://leetcode.com/problems/word-pattern/
// Approaches: 1) two hash maps, letter->word and word->letter  2) one map of first-seen index  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: first-seen index on both sides. Time O(|pattern| + |s|), Space O(n). PRIMARY.
// A bijection holds exactly when the two sequences have the same "shape": position i and position
// j hold the same letter iff they hold the same word. Recording, for each letter and each word,
// the index where it was first seen and demanding the two indices agree at every position enforces
// both directions at once, with no second map lookup and no pair of maps to keep in sync.
// The length check is separate and cannot be folded in: "abc" against "dog cat" must be false
// before any mapping is attempted, and the word stream simply runs out.
class Solution {
public:
    bool wordPattern(string pattern, string s) {
        vector<string> words;
        {
            istringstream in(s);
            string w;
            while (in >> w) words.push_back(w);
        }
        if (words.size() != pattern.size()) return false;

        array<int, 26> firstLetter{};
        firstLetter.fill(-1);
        unordered_map<string, int> firstWord;
        for (int i = 0; i < (int)words.size(); ++i) {
            int c = pattern[i] - 'a';
            auto it = firstWord.find(words[i]);
            int fw = (it == firstWord.end()) ? -1 : it->second;
            if (firstLetter[c] != fw) return false;
            if (fw == -1) {
                firstLetter[c] = i;
                firstWord[words[i]] = i;
            }
        }
        return true;
    }
};

// ===== Approach 1: the two explicit maps. Time O(|pattern| + |s|), Space O(n). Kept because it is
// the statement transcribed literally: letter -> word must be a function, word -> letter must be a
// function, and both together are the bijection. Checking only the first is the classic bug.
class SolutionTwoMaps {
public:
    bool wordPattern(string pattern, string s) {
        vector<string> words;
        {
            istringstream in(s);
            string w;
            while (in >> w) words.push_back(w);
        }
        if (words.size() != pattern.size()) return false;

        unordered_map<char, string> l2w;
        unordered_map<string, char> w2l;
        for (int i = 0; i < (int)words.size(); ++i) {
            char c = pattern[i];
            const string& w = words[i];
            auto a = l2w.find(c);
            if (a != l2w.end()) { if (a->second != w) return false; }
            else l2w[c] = w;
            auto b = w2l.find(w);
            if (b != w2l.end()) { if (b->second != c) return false; }
            else w2l[w] = c;
        }
        return true;
    }
};

#ifndef LEETCODE_SUBMIT
// ===== WRONG on purpose: only the letter -> word direction. It passes all three official samples
// ("abba"/"dog cat cat dog" true, "abba"/"dog cat cat fish" false, "aaaa"/"dog cat cat dog" false),
// because in each one the contradiction shows up on the letter side first. It fails whenever two
// distinct letters map onto the same word, which no sample exercises.
class SolutionWrongOneWay {
public:
    bool wordPattern(string pattern, string s) {
        vector<string> words;
        {
            istringstream in(s);
            string w;
            while (in >> w) words.push_back(w);
        }
        if (words.size() != pattern.size()) return false;
        unordered_map<char, string> l2w;
        for (int i = 0; i < (int)words.size(); ++i) {
            auto [it, fresh] = l2w.emplace(pattern[i], words[i]);
            if (!fresh && it->second != words[i]) return false;
        }
        return true;
    }
};

int main() {
    auto both = [](string p, string s) {
        bool a = Solution().wordPattern(p, s);
        bool b = SolutionTwoMaps().wordPattern(p, s);
        assert(a == b);
        return a;
    };
    assert(both("abba", "dog cat cat dog") == true);     // sample 1
    assert(both("abba", "dog cat cat fish") == false);   // sample 2
    assert(both("aaaa", "dog cat cat dog") == false);    // sample 3
    assert(both("a", "dog") == true);                    // shortest legal input on both sides
    assert(both("a", "dog dog") == false);               // more words than letters
    assert(both("aa", "dog") == false);                  // more letters than words
    assert(both("aaa", "dog dog dog") == true);          // one letter, one word, repeated
    assert(both("ab", "dog dog") == false);              // two letters onto one word: not injective
    {   // the separating input for the one-direction bug, and proof it agrees on the samples
        assert(SolutionWrongOneWay().wordPattern("abba", "dog cat cat dog") == true);
        assert(SolutionWrongOneWay().wordPattern("abba", "dog cat cat fish") == false);
        assert(SolutionWrongOneWay().wordPattern("aaaa", "dog cat cat dog") == false);
        assert(SolutionWrongOneWay().wordPattern("abba", "dog dog dog dog") == true);
        assert(both("abba", "dog dog dog dog") == false);
    }
    {   // length mismatch where the shared prefix is a perfectly good bijection: the count check,
        // not the mapping, is what rejects this
        assert(both("abc", "dog cat") == false);
        assert(both("ab", "dog cat bird") == false);
    }
    {   // pattern at the stated limit: 300 letters, 300 words, a clean bijection over 26 letters
        string p;
        string s;
        for (int i = 0; i < 300; ++i) {
            char c = char('a' + i % 26);
            p += c;
            s += string(1, c) + "word";
            if (i + 1 < 300) s += ' ';
        }
        assert(both(p, s) == true);
        s.back() = 'z';                                  // break the last word only
        assert(both(p, s) == false);
    }
    puts("word-pattern: ok");
}
#endif
