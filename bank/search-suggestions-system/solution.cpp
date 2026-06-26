// search-suggestions-system | LC 1268 | Medium | https://leetcode.com/problems/search-suggestions-system/
// Approaches: 1) sort once, then a shrinking [lo, hi) window over the sorted array, O(sum + |W|) after
//                the sort <- primary
//             2) sort + lower_bound per prefix, the same idea spelled out with binary search
//             3) trie carrying the three smallest completions at every node, O(sum) build, O(1) query
// Which is "better" is settled by the real bounds, and they are lopsided: products.length <= 1000 but
// sum(products[i].length) <= 2e4, while searchWord.length <= 1000. So there are at most 1000 strings
// totalling 20000 characters, and the sort is 1000 * log(1000) string compares over short strings.
// Any of the three is instant; the window version wins on code size and needs no extra structure, so
// it is primary. The trie is the answer an interviewer is usually fishing for and costs 20000 nodes.
//
// Sorting is not an optimization, it is the specification: "the three lexicographically minimums".
// Once sorted, the products sharing any prefix form a CONTIGUOUS block, and the block for a longer
// prefix is nested inside the block for a shorter one. That nesting is what lets two pointers only
// ever move inward, one step per product, across the whole search word.
//
// Two traps:
//   - the output always has exactly searchWord.length rows. Once a prefix matches nothing, every
//     longer prefix matches nothing either, but the empty rows must still be emitted. Breaking out of
//     the loop early and returning a short list passes both samples (in both, every prefix matches)
//     and fails the judge.
//   - a product SHORTER than the current prefix never matches, even if it is a prefix of the prefix.
//     products = ["a"], searchWord = "ab" answers [["a"], []].
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sorted array + shrinking window. Time O(sum log P + sum + |W|), Space O(1) beyond
// the sort and the output. PRIMARY.
// lo and hi bound the block of products matching the prefix typed so far. Typing character c at
// position i can only shrink the block, and it shrinks from both ends: drop products from the front
// whose i-th character is not c (or that are too short), and from the back likewise. Each pointer
// moves at most P times in total over the whole word, so the scan is linear, not |W| * P.
class Solution {
public:
    vector<vector<string>> suggestedProducts(vector<string>& products, string searchWord) {
        sort(products.begin(), products.end());
        int lo = 0, hi = (int)products.size();           // [lo, hi) currently matches the prefix
        vector<vector<string>> res;
        res.reserve(searchWord.size());
        for (int i = 0; i < (int)searchWord.size(); ++i) {
            char c = searchWord[i];
            while (lo < hi && ((int)products[lo].size() <= i || products[lo][i] != c)) ++lo;
            while (lo < hi && ((int)products[hi - 1].size() <= i || products[hi - 1][i] != c)) --hi;
            res.emplace_back(products.begin() + lo,
                             products.begin() + min(hi, lo + 3));   // at most three, already sorted
        }
        return res;                                      // exactly searchWord.size() rows
    }
};

// ===== Approach 2: sorted array + lower_bound per prefix. Time O(sum log P + |W| log P * L).
// Same reasoning, less bookkeeping: binary search the first product >= prefix, then take up to three
// consecutive products that still start with the prefix. Slower in theory because every comparison
// re-reads the prefix, but with |W| <= 1000 and 1000 products it is a few million character compares.
// Written out because "binary search the answer" is the hint LeetCode gives.
class SolutionBinarySearch {
public:
    vector<vector<string>> suggestedProducts(vector<string>& products, string searchWord) {
        sort(products.begin(), products.end());
        vector<vector<string>> res;
        string prefix;
        for (char c : searchWord) {
            prefix += c;
            vector<string> row;
            auto it = lower_bound(products.begin(), products.end(), prefix);
            for (int t = 0; t < 3 && it != products.end(); ++t, ++it) {
                if (it->size() < prefix.size()) break;             // too short to carry the prefix
                if (it->compare(0, prefix.size(), prefix) != 0) break;
                row.push_back(*it);
            }
            res.push_back(move(row));                    // pushed even when empty
        }
        return res;
    }
};

// ===== Approach 3: trie with the three smallest completions cached per node. Time O(sum) to build
// once products are sorted, O(|W|) to answer everything. Space O(sum) nodes.
// Insert in sorted order and append to each node's list only while it holds fewer than three; the
// first three arrivals at a node are then exactly the three lexicographically smallest words through
// it. Query walks the word and copies the list, falling off the trie the moment a prefix is unknown.
class SolutionTrie {
    struct TrieNode {
        int child[26];
        vector<string> top;
        TrieNode() { fill(begin(child), end(child), -1); }
    };

public:
    vector<vector<string>> suggestedProducts(vector<string>& products, string searchWord) {
        sort(products.begin(), products.end());
        vector<TrieNode> t(1);
        for (const string& w : products) {
            int cur = 0;
            for (char c : w) {
                int k = c - 'a';
                if (t[cur].child[k] == -1) {
                    t.push_back(TrieNode());
                    t[cur].child[k] = (int)t.size() - 1;
                }
                cur = t[cur].child[k];
                if (t[cur].top.size() < 3) t[cur].top.push_back(w);
            }
        }
        vector<vector<string>> res;
        int cur = 0;
        bool alive = true;
        for (char c : searchWord) {
            if (alive) {
                int k = c - 'a';
                if (t[cur].child[k] == -1) alive = false;
                else cur = t[cur].child[k];
            }
            res.push_back(alive ? t[cur].top : vector<string>{});
        }
        return res;
    }
};

// ===== WRONG on purpose: stops emitting rows once a prefix matches nothing, so the returned list is
// shorter than searchWord. Both official samples match at every prefix, so both pass. The separator
// has to be constructed: products = ["a"], searchWord = "ab" must answer [["a"], []] and this returns
// [["a"]].
class SolutionWrongEarlyStop {
public:
    vector<vector<string>> suggestedProducts(vector<string>& products, string searchWord) {
        sort(products.begin(), products.end());
        vector<vector<string>> res;
        string prefix;
        for (char c : searchWord) {
            prefix += c;
            vector<string> row;
            auto it = lower_bound(products.begin(), products.end(), prefix);
            for (int t = 0; t < 3 && it != products.end(); ++t, ++it) {
                if (it->size() < prefix.size() || it->compare(0, prefix.size(), prefix) != 0) break;
                row.push_back(*it);
            }
            if (row.empty()) break;                      // BUG: the remaining rows are dropped
            res.push_back(move(row));
        }
        return res;
    }
};

#ifndef LEETCODE_SUBMIT
namespace {

using Rows = vector<vector<string>>;

// Reference answer straight from the definition: filter, sort, take three. O(P * |W| * L), only for
// checking. Note it emits a row for every position no matter what.
Rows reference(vector<string> products, const string& word) {
    Rows res;
    string prefix;
    for (char c : word) {
        prefix += c;
        vector<string> hits;
        for (const string& p : products)
            if (p.size() >= prefix.size() && p.compare(0, prefix.size(), prefix) == 0)
                hits.push_back(p);
        sort(hits.begin(), hits.end());
        if (hits.size() > 3) hits.resize(3);
        res.push_back(hits);
    }
    return res;
}

template <class S>
Rows call(S sol, vector<string> products, const string& word) {
    return sol.suggestedProducts(products, word);        // by value: the solutions sort in place
}

}  // namespace

int main() {
    // Sample 1.
    {
        vector<string> p{"mobile", "mouse", "moneypot", "monitor", "mousepad"};
        Rows want{{"mobile", "moneypot", "monitor"},
                  {"mobile", "moneypot", "monitor"},
                  {"mouse", "mousepad"},
                  {"mouse", "mousepad"},
                  {"mouse", "mousepad"}};
        assert(call(Solution(), p, "mouse") == want);
        assert(call(SolutionBinarySearch(), p, "mouse") == want);
        assert(call(SolutionTrie(), p, "mouse") == want);
        assert(reference(p, "mouse") == want);
    }
    // Sample 2: one product, and it is the whole search word, so it is suggested at every step.
    {
        vector<string> p{"havana"};
        Rows want(6, vector<string>{"havana"});
        assert(call(Solution(), p, "havana") == want);
        assert(call(SolutionBinarySearch(), p, "havana") == want);
        assert(call(SolutionTrie(), p, "havana") == want);
    }

    // The early-stop bug passes both samples and fails on a prefix that runs off the end.
    {
        vector<string> s1{"mobile", "mouse", "moneypot", "monitor", "mousepad"};
        assert(call(SolutionWrongEarlyStop(), s1, "mouse") == reference(s1, "mouse"));
        vector<string> s2{"havana"};
        assert(call(SolutionWrongEarlyStop(), s2, "havana") == reference(s2, "havana"));

        vector<string> sep{"a"};
        Rows want{{"a"}, {}};
        assert(call(Solution(), sep, "ab") == want);
        assert(call(SolutionBinarySearch(), sep, "ab") == want);
        assert(call(SolutionTrie(), sep, "ab") == want);
        Rows bad = call(SolutionWrongEarlyStop(), sep, "ab");
        assert(bad.size() == 1u && bad != want);
    }

    // A product shorter than the prefix must not match, and a product equal to the prefix must.
    {
        vector<string> p{"a", "ab", "abc"};
        Rows want{{"a", "ab", "abc"}, {"ab", "abc"}, {"abc"}};
        assert(call(Solution(), p, "abc") == want);
        assert(call(SolutionTrie(), p, "abc") == want);
    }
    // Nothing matches from the very first character: every row is empty, and there are |W| of them.
    {
        vector<string> p{"zzz"};
        Rows want(4, vector<string>{});
        assert(call(Solution(), p, "abcd") == want);
        assert(call(SolutionBinarySearch(), p, "abcd") == want);
        assert(call(SolutionTrie(), p, "abcd") == want);
    }
    // More than three matches: only the three smallest, and only in sorted order. Input order here
    // is deliberately reverse-sorted so an unsorted solution is caught.
    {
        vector<string> p{"ae", "ad", "ac", "ab", "aa"};
        Rows want{{"aa", "ab", "ac"}, {"aa", "ab", "ac"}};
        assert(call(Solution(), p, "aa") != want);       // second row narrows to "aa" only
        Rows got = call(Solution(), p, "aa");
        assert((got == Rows{{"aa", "ab", "ac"}, {"aa"}}));
        assert(got == reference(p, "aa"));
        assert(call(SolutionTrie(), p, "aa") == got);
    }
    // searchWord longer than every product, matching for a while then dying.
    {
        vector<string> p{"ab", "abc"};
        Rows want{{"ab", "abc"}, {"ab", "abc"}, {"abc"}, {}, {}};
        assert(call(Solution(), p, "abcde") == want);
        assert(call(SolutionBinarySearch(), p, "abcde") == want);
        assert(call(SolutionTrie(), p, "abcde") == want);
    }

    // Randomized: all three against the reference, over a tiny alphabet so prefixes collide hard.
    {
        mt19937 rng(1268);
        for (int trial = 0; trial < 600; ++trial) {
            int np = 1 + (int)(rng() % 12);
            set<string> uniq;                            // products are guaranteed unique
            while ((int)uniq.size() < np) {
                int len = 1 + (int)(rng() % 5);
                string w;
                for (int i = 0; i < len; ++i) w += char('a' + rng() % 3);
                uniq.insert(w);
            }
            vector<string> p(uniq.begin(), uniq.end());
            shuffle(p.begin(), p.end(), rng);            // input order must not matter
            int wl = 1 + (int)(rng() % 6);
            string word;
            for (int i = 0; i < wl; ++i) word += char('a' + rng() % 3);

            Rows want = reference(p, word);
            assert((int)want.size() == wl);
            assert(call(Solution(), p, word) == want);
            assert(call(SolutionBinarySearch(), p, word) == want);
            assert(call(SolutionTrie(), p, word) == want);
        }
    }

    // Stress at the stated limits: 1000 products totalling 2e4 characters, searchWord 1000 long.
    // The long word is mostly a tail that matches nothing, which is exactly the shape the early-stop
    // bug mangles, and it must still produce 1000 rows.
    {
        vector<string> p;
        for (int i = 0; i < 1000; ++i) {
            string w = "prod";
            int v = i;
            for (int d = 0; d < 4; ++d) { w += char('a' + v % 10); v /= 10; }
            w += string(12, 'z');                        // 20 characters each, 20000 total
            p.push_back(w);
        }
        assert(p.size() == 1000u);
        {
            size_t total = 0;
            for (const string& w : p) total += w.size();
            assert(total == 20000u);
        }
        string word(1000, 'p');
        word[1] = 'r'; word[2] = 'o'; word[3] = 'd';     // "prod" then 996 more 'p'
        Rows got = call(Solution(), p, word);
        assert(got.size() == 1000u);
        assert(got[0].size() == 3u && got[3].size() == 3u);
        for (size_t i = 4; i < got.size(); ++i) assert(got[i].empty());
        assert(call(SolutionBinarySearch(), p, word) == got);
        assert(call(SolutionTrie(), p, word) == got);
    }
    // A single 3000-character product with a 1000-character search word that fully matches it: the
    // per-product length limit, exercised.
    {
        vector<string> p{string(3000, 'q')};
        string word(1000, 'q');
        Rows got = call(Solution(), p, word);
        assert(got.size() == 1000u);
        for (const auto& row : got) assert((row == vector<string>{p[0]}));
        assert(call(SolutionTrie(), p, word) == got);
    }

    puts("search-suggestions-system: ok");
}
#endif
