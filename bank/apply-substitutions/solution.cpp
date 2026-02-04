// apply-substitutions | LC 3481 | Medium | https://leetcode.com/problems/apply-substitutions/
// Approaches: 1) memoized DFS expansion, O(total output)  <- primary  2) Kahn topological sort, then expand in order
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: expand each key on demand, memoize the fully expanded string. PRIMARY.
// Time O(sum of expanded value lengths), Space the same.
//
// The whole problem is "one pass of textual replacement is not enough": a value may itself
// contain %X%, so replacing %C% with "abc%B%" leaves a placeholder behind. You either expand
// keys in dependency order first (approach 2) or recurse and memoize (here).
//
// The statement guarantees "There are no cyclic dependencies between replacement keys", which
// is exactly what makes the plain recursion terminate. Without that guarantee this function
// would recurse forever on A -> B -> A, and you would need a three-state visit marker
// (unvisited / on-stack / done) to detect it. The problem never asks what to return for a
// cycle, so no detection code is carried here; `expanded` doubles as the "done" set.
//
// Size bound: at most 10 keys, each value at most 8 characters, so at most 2 placeholders
// ("%A%%B%" is 6 chars) per value. A depth-10 chain that doubles at every level tops out
// around 2^9 characters per key, so the fully expanded text stays in the low thousands. No
// need to be clever about string concatenation.
class Solution {
public:
    string applySubstitutions(vector<vector<string>>& replacements, string text) {
        val.assign(26, "");
        has.assign(26, false);
        expanded.assign(26, false);
        for (auto& r : replacements) {
            int k = r[0][0] - 'A';
            val[k] = r[1];
            has[k] = true;
        }
        return substitute(text);
    }

private:
    vector<string> val;        // raw value per key, may still contain placeholders
    vector<char> has;          // key present in the mapping
    vector<char> expanded;     // val[k] is now placeholder-free (memo flag)

    // Replace every %X% in s by the fully expanded value of X. Literal characters pass through.
    string substitute(const string& s) {
        string out;
        out.reserve(s.size());
        for (size_t i = 0; i < s.size(); ) {
            // A placeholder is exactly '%', one key character, '%'. Anything else is literal.
            if (s[i] == '%' && i + 2 < s.size() && s[i + 2] == '%') {
                int k = s[i + 1] - 'A';
                if (k >= 0 && k < 26 && has[k]) {
                    out += expand(k);
                    i += 3;
                    continue;
                }
            }
            out += s[i++];
        }
        return out;
    }

    const string& expand(int k) {
        if (!expanded[k]) {
            expanded[k] = true;      // set before recursing is safe only because the input is acyclic
            val[k] = substitute(val[k]);
        }
        return val[k];
    }
};

// ===== Approach 2: build the dependency graph, Kahn topological sort, expand in that order.
// Time O(K^2 + total output) for K <= 10 keys, Space O(K + total output). This is the route the
// official hints take. Edge X -> Y when value[Y] mentions %X%, so X must be finished first.
// Kept because it makes the acyclicity assumption explicit: if the queue drains before all keys
// are emitted, the input had a cycle. The recursion in approach 1 hides that condition.
class SolutionTopo {
public:
    string applySubstitutions(vector<vector<string>>& replacements, string text) {
        vector<string> val(26);
        vector<char> has(26, false);
        for (auto& r : replacements) {
            int k = r[0][0] - 'A';
            val[k] = r[1];
            has[k] = true;
        }

        vector<vector<int>> out(26);      // out[x] = keys whose value mentions %x%
        vector<int> indeg(26, 0);         // indeg[y] = number of distinct placeholders in value[y]
        for (int y = 0; y < 26; ++y) {
            if (!has[y]) continue;
            for (int x : placeholders(val[y], has)) {
                out[x].push_back(y);
                ++indeg[y];
            }
        }

        deque<int> q;
        for (int k = 0; k < 26; ++k)
            if (has[k] && indeg[k] == 0) q.push_back(k);

        int done = 0, total = 0;
        for (int k = 0; k < 26; ++k) total += has[k];
        while (!q.empty()) {
            int x = q.front();
            q.pop_front();
            ++done;
            val[x] = apply(val[x], val, has);   // every dependency of x is already expanded
            for (int y : out[x])
                if (--indeg[y] == 0) q.push_back(y);
        }
        (void)done;
        assert(done == total && "cyclic dependency: the statement rules this out");

        return apply(text, val, has);
    }

private:
    // Every placeholder occurrence in s, with repeats: %B%%B% contributes two edges, so the
    // in-degree matches the number of times the edge will be decremented. Counting distinct
    // keys instead would leave in-degrees stuck above zero.
    static vector<int> placeholders(const string& s, const vector<char>& has) {
        vector<int> ks;
        for (size_t i = 0; i + 2 < s.size(); ++i) {
            if (s[i] != '%' || s[i + 2] != '%') continue;
            int k = s[i + 1] - 'A';
            if (k >= 0 && k < 26 && has[k]) { ks.push_back(k); i += 2; }
        }
        return ks;
    }

    static string apply(const string& s, const vector<string>& val, const vector<char>& has) {
        string out;
        for (size_t i = 0; i < s.size(); ) {
            if (s[i] == '%' && i + 2 < s.size() && s[i + 2] == '%') {
                int k = s[i + 1] - 'A';
                if (k >= 0 && k < 26 && has[k]) { out += val[k]; i += 3; continue; }
            }
            out += s[i++];
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static vector<vector<string>> mk(initializer_list<pair<const char*, const char*>> kv) {
    vector<vector<string>> r;
    for (auto& p : kv) r.push_back({p.first, p.second});
    return r;
}

static void both(vector<vector<string>> rep, const string& text, const string& want) {
    auto a = rep, b = rep;
    assert(Solution().applySubstitutions(a, text) == want);
    assert(SolutionTopo().applySubstitutions(b, text) == want);
}

int main() {
    // Example 1: no nesting at all, one flat pass would already be right.
    both(mk({{"A", "abc"}, {"B", "def"}}), "%A%_%B%", "abc_def");

    // Example 2: %C% expands to "abc%B%", so a single left-to-right pass over the text leaves
    // a placeholder behind. This is the case that kills the careless version.
    both(mk({{"A", "bce"}, {"B", "ace"}, {"C", "abc%B%"}}), "%A%_%B%_%C%", "bce_ace_abcace");

    // Single replacement, the minimum size the constraints allow (text.length == 4*1 - 1 == 3).
    both(mk({{"A", "zz"}}), "%A%", "zz");

    // Chain A -> B -> C where every value is nothing but a placeholder. Substituting the text in
    // key order instead of dependency order gives "%B%" or "%C%" instead of "z".
    both(mk({{"A", "%B%"}, {"B", "%C%"}, {"C", "z"}}), "%A%_%B%_%C%", "z_z_z");

    // A value that is a placeholder followed by literal text, plus the same key used twice in one
    // value: memoization has to return the expanded form, not the raw one.
    both(mk({{"A", "%B%%B%"}, {"B", "xy"}}), "%A%_%B%", "xyxy_xy");

    // Literal '%' handling: a lone '%' that is not part of a well-formed %KEY% must survive, and
    // a key not in the mapping cannot appear (the statement guarantees it), so only the literal
    // case is exercised here.
    {
        auto r = mk({{"A", "a%b"}});
        assert(Solution().applySubstitutions(r, "%A%") == "a%b");
    }

    // Worst legal shape: 10 keys, depth-10 chain, each level doubling. J = "z", I = "%J%%J%", ...
    // so A expands to 2^9 = 512 copies of 'z'. Checks that both the recursion depth and the
    // string growth stay sane, and that memoization is actually doing its job (an unmemoized
    // expansion would still finish here, but the shape is the reason the memo exists).
    {
        vector<vector<string>> rep;
        string keys = "ABCDEFGHIJ";
        for (int i = 0; i < 9; ++i) {
            string child(1, keys[i + 1]);
            rep.push_back({string(1, keys[i]), "%" + child + "%%" + child + "%"});
        }
        rep.push_back({"J", "z"});

        string text;
        for (int i = 0; i < 10; ++i) {
            if (i) text += '_';
            text += "%" + string(1, keys[i]) + "%";
        }
        assert((int)text.size() == 4 * (int)rep.size() - 1);   // the stated text.length identity

        string want;
        for (int i = 0; i < 10; ++i) {
            if (i) want += '_';
            want += string(1u << (9 - i), 'z');
        }
        auto a = rep, b = rep;
        assert(Solution().applySubstitutions(a, text) == want);
        assert(SolutionTopo().applySubstitutions(b, text) == want);
        assert(want.size() == 512u + 256 + 128 + 64 + 32 + 16 + 8 + 4 + 2 + 1 + 9);
    }

    // Diamond: D depends on B and C, both of which depend on A. A must be expanded once and
    // reused; a topological order that emits B before A would produce "%A%b".
    both(mk({{"A", "q"}, {"B", "%A%b"}, {"C", "%A%c"}, {"D", "%B%%C%"}}),
         "%A%_%B%_%C%_%D%", "q_qb_qc_qbqc");

    // The mapping object must not be mutated in a way that breaks a second call on fresh input:
    // approach 1 rewrites val[] in place, so run two different problems through one instance.
    {
        Solution s;
        auto r1 = mk({{"A", "%B%"}, {"B", "1"}});
        auto r2 = mk({{"A", "%B%"}, {"B", "2"}});
        assert(s.applySubstitutions(r1, "%A%") == "1");
        assert(s.applySubstitutions(r2, "%A%") == "2");
    }

    puts("apply-substitutions: ok");
}
#endif
