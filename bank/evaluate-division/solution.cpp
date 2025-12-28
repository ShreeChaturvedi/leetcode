// evaluate-division | LC 399 | Medium | https://leetcode.com/problems/evaluate-division/
// Approaches: 1) weighted union-find, each node stores its ratio to its parent  <- primary
//             2) DFS over the equation graph, multiplying edge weights along the path
// C++ only: nothing here needs a second language.
#include <bits/stdc++.h>
using namespace std;

// What the statement actually promises, since it decides how much defensive work is needed:
//   - "The input is always valid ... no division by zero and ... no contradiction." So there is no
//     need to detect an inconsistent system, and values[i] > 0 means no zero weight ever appears.
//   - "The variables that do not occur in the list of equations are undefined." So an unseen
//     variable is -1.0 even for the identity query: x / x is -1.0, while a / a is 1.0 when a
//     appears in some equation. That asymmetry is the one thing this problem tests that a naive
//     "same string means 1.0" shortcut gets wrong.
//   - Two variables that both appear but sit in different components are also -1.0.
// Bounds are tiny (<= 20 equations, <= 20 queries), so either approach is instant; the point is the
// modelling. Ratios can reach 20^20 with the stated value cap, still far inside double's range.

// ===== Approach 1: weighted union-find. Time O((E + Q) * alpha) amortized, Space O(V). PRIMARY.
// weight_[x] is the value of x divided by the value of its parent. Path compression multiplies the
// weights along the way, so after a find every node points at the root with its ratio to the root.
// A query is then one division of two ratios to the common root, and "different roots" is exactly
// "not derivable".
class Solution {
public:
    vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values,
                                vector<vector<string>>& queries) {
        parent_.clear();
        weight_.clear();
        for (size_t i = 0; i < equations.size(); ++i) {
            const string& a = equations[i][0];
            const string& b = equations[i][1];
            add(a); add(b);
            unite(a, b, values[i]);
        }
        vector<double> out;
        out.reserve(queries.size());
        for (const auto& q : queries) {
            const string& c = q[0];
            const string& d = q[1];
            if (!parent_.count(c) || !parent_.count(d)) { out.push_back(-1.0); continue; }
            if (find(c) != find(d)) { out.push_back(-1.0); continue; }
            out.push_back(weight_[c] / weight_[d]);      // (c/root) / (d/root)
        }
        return out;
    }
private:
    unordered_map<string, string> parent_;
    unordered_map<string, double> weight_;               // weight_[x] = value(x) / value(parent_[x])

    void add(const string& x) {
        if (parent_.count(x)) return;
        parent_[x] = x;
        weight_[x] = 1.0;
    }
    string find(const string& x) {
        if (parent_[x] == x) return x;
        string root = find(parent_[x]);
        weight_[x] *= weight_[parent_[x]];               // x/parent * parent/root = x/root
        parent_[x] = root;
        return root;
    }
    void unite(const string& a, const string& b, double v) {   // a / b = v
        string ra = find(a), rb = find(b);
        if (ra == rb) return;                            // already related; no contradiction possible
        parent_[ra] = rb;
        // want a/b = v. a/b = (a/ra * ra/rb) / (b/rb), so ra/rb = v * (b/rb) / (a/ra).
        weight_[ra] = v * weight_[b] / weight_[a];
    }
};

// ===== Approach 2: DFS per query over the equation graph. Time O(Q * (V + E)), Space O(V + E).
// Each equation a/b = v is an edge a -> b of weight v and b -> a of weight 1/v. A query c/d is a
// path product from c to d, and any path gives the same product because the statement rules out
// contradictions. Simpler to see and to debug, and with 20 queries the repeated traversal costs
// nothing; the union-find version is what scales when the queries outnumber the equations.
class SolutionGraph {
public:
    vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values,
                                vector<vector<string>>& queries) {
        unordered_map<string, vector<pair<string, double>>> g;
        for (size_t i = 0; i < equations.size(); ++i) {
            g[equations[i][0]].push_back({equations[i][1], values[i]});
            g[equations[i][1]].push_back({equations[i][0], 1.0 / values[i]});
        }
        vector<double> out;
        out.reserve(queries.size());
        for (const auto& q : queries) {
            if (!g.count(q[0]) || !g.count(q[1])) { out.push_back(-1.0); continue; }
            unordered_set<string> seen{q[0]};
            out.push_back(dfs(g, q[0], q[1], 1.0, seen));
        }
        return out;
    }
private:
    double dfs(unordered_map<string, vector<pair<string, double>>>& g, const string& cur,
               const string& goal, double acc, unordered_set<string>& seen) {
        if (cur == goal) return acc;                     // covers a/a = 1.0 for a known variable
        for (auto& [nxt, w] : g[cur]) {
            if (seen.count(nxt)) continue;
            seen.insert(nxt);
            double got = dfs(g, nxt, goal, acc * w, seen);
            if (got != -1.0) return got;
        }
        return -1.0;
    }
};

#ifndef LEETCODE_SUBMIT
static bool close(double a, double b) {                  // relative tolerance: ratios reach 20^20
    if (a == -1.0 || b == -1.0) return a == b;           // the sentinel must match exactly
    return fabs(a - b) <= 1e-6 * max(1.0, fabs(b));
}

static void check(vector<vector<string>> eq, vector<double> vals, vector<vector<string>> qs,
                  vector<double> want) {
    vector<double> got1 = Solution().calcEquation(eq, vals, qs);
    vector<double> got2 = SolutionGraph().calcEquation(eq, vals, qs);
    assert(got1.size() == want.size() && got2.size() == want.size());
    for (size_t i = 0; i < want.size(); ++i) {
        assert(close(got1[i], want[i]));
        assert(close(got2[i], want[i]));
    }
}

int main() {
    check({{"a", "b"}, {"b", "c"}}, {2.0, 3.0},
          {{"a", "c"}, {"b", "a"}, {"a", "e"}, {"a", "a"}, {"x", "x"}},
          {6.0, 0.5, -1.0, 1.0, -1.0});                  // sample 1: a/a is 1, x/x is -1
    check({{"a", "b"}, {"b", "c"}, {"bc", "cd"}}, {1.5, 2.5, 5.0},
          {{"a", "c"}, {"c", "b"}, {"bc", "cd"}, {"cd", "bc"}},
          {3.75, 0.4, 5.0, 0.2});                        // sample 2: two disconnected components
    check({{"a", "b"}}, {0.5}, {{"a", "b"}, {"b", "a"}, {"a", "c"}, {"x", "y"}},
          {0.5, 2.0, -1.0, -1.0});                       // sample 3
    check({{"a", "b"}}, {2.0}, {{"a", "a"}, {"b", "b"}}, {1.0, 1.0});   // identity on known vars
    check({{"a", "b"}, {"c", "d"}}, {2.0, 3.0},
          {{"a", "c"}, {"a", "d"}, {"b", "c"}, {"d", "a"}},
          {-1.0, -1.0, -1.0, -1.0});                     // both known, different components
    check({{"x1", "x2"}, {"x2", "x3"}, {"x3", "x4"}, {"x4", "x5"}}, {3.0, 4.0, 5.0, 6.0},
          {{"x1", "x5"}, {"x5", "x1"}, {"x2", "x4"}},
          {360.0, 1.0 / 360.0, 20.0});                   // a chain, product of the whole path
    check({{"a", "b"}, {"b", "a"}}, {2.0, 0.5}, {{"a", "b"}, {"b", "a"}}, {2.0, 0.5});
                                                         // a redundant, consistent second equation
    check({{"a", "b"}, {"b", "c"}, {"a", "c"}}, {2.0, 3.0, 6.0},
          {{"c", "a"}, {"a", "c"}}, {1.0 / 6.0, 6.0});   // a cycle: any path gives the same product
    {   // 20 equations forming one chain with values at the stated cap of 20.0: the ratio across
        // the chain is 20^20 = 1.048576e26, which double represents exactly enough for 1e-6 relative
        vector<vector<string>> eq;
        vector<double> vals;
        for (int i = 0; i < 20; ++i) {
            eq.push_back({"v" + to_string(i), "v" + to_string(i + 1)});
            vals.push_back(20.0);
        }
        check(eq, vals, {{"v0", "v20"}, {"v20", "v0"}}, {pow(20.0, 20), pow(20.0, -20)});
    }
    {   // randomized: assign each variable a secret positive value, derive the equations from it,
        // and check every query against the ground-truth ratio (or -1 across components)
        mt19937 rng(399);
        for (int trial = 0; trial < 300; ++trial) {
            int k = 2 + (int)(rng() % 8);
            vector<double> secret(k);
            for (int i = 0; i < k; ++i) secret[i] = 1.0 + (double)(rng() % 1900) / 100.0;
            int m = 1 + (int)(rng() % 20);
            vector<vector<string>> eq;
            vector<double> vals;
            vector<int> comp(k);
            for (int i = 0; i < k; ++i) comp[i] = i;
            function<int(int)> root = [&](int x) { while (comp[x] != x) x = comp[x] = comp[comp[x]]; return x; };
            set<int> present;
            for (int i = 0; i < m; ++i) {
                int a = rng() % k, b = rng() % k;
                if (a == b) continue;                    // an equation a/a would be degenerate input
                eq.push_back({"v" + to_string(a), "v" + to_string(b)});
                vals.push_back(secret[a] / secret[b]);
                comp[root(a)] = root(b);
                present.insert(a);
                present.insert(b);
            }
            if (eq.empty()) continue;                    // equations.length >= 1 per the constraints
            vector<vector<string>> qs;
            vector<double> want;
            for (int i = 0; i < 20; ++i) {
                int c = rng() % (k + 2), d = rng() % (k + 2);   // k, k+1 are never-seen variables
                qs.push_back({"v" + to_string(c), "v" + to_string(d)});
                bool known = c < k && d < k && present.count(c) && present.count(d);
                want.push_back(known && root(c) == root(d) ? secret[c] / secret[d] : -1.0);
            }
            check(eq, vals, qs, want);
        }
    }
    puts("evaluate-division: ok");
}
#endif
