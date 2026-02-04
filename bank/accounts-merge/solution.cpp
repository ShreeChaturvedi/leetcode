// accounts-merge | LC 721 | Medium | https://leetcode.com/problems/accounts-merge/
// Approaches: 1) DFS over an email adjacency graph, O(sum * alpha ignored)
//             2) union-find over emails, O(sum * a(sum) + sum log sum) for the sort  <- primary
//
// Restated as a graph: every email is a node, every account is a clique over its own emails, and
// an answer is one connected component. Accounts merge transitively, so a pairwise "do these two
// accounts share an email" pass is wrong: with A~B on one email and B~C on another, A and C end
// up together without ever sharing an email themselves.
//
// Union-find over emails, not over accounts. Union each account's emails to its first email; that
// is n-1 unions per account rather than the full clique and gives the same components.
//
// Name recovery. The DSU roots an arbitrary email, and the root email's own name is not something
// you can look up from the DSU. Record name[email] = accounts[i][0] as you scan. The statement
// guarantees all of one person's accounts carry the same name, so any email in the component
// answers for the whole component. It also warns the converse: same name does NOT imply same
// person, which is why nothing here is ever keyed by name. The two Johns in the sample that share
// no email must stay apart.
//
// Output ordering, which is graded:
//   * emails within a row are sorted, plain lexicographic string order. In the sample that gives
//     john00@ < john_newyork@ < johnsmith@, because '0' (48) < '_' (95) < 's' (115).
//   * the name is element 0 and is NOT part of that sort. Sorting the whole row including the name
//     happens to look right whenever the name is capitalised, since 'J' (74) precedes any
//     lowercase letter, and breaks the moment a name is lowercase. Build the row as name +
//     sorted(emails).
//   * the rows themselves may come back in any order.
//
// Sizes: at most 1000 * 10 = 10000 emails, so nothing here needs to be clever about memory.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: union-find over emails. Time O(S log S) dominated by the sort, Space O(S),
// S = total emails across all accounts. PRIMARY.
class Solution {
    vector<int> parent, sz;

    int find(int x) {
        while (parent[x] != x) x = parent[x] = parent[parent[x]];  // path halving
        return x;
    }

    void unite(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
    }

public:
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        unordered_map<string, int> id;    // email -> node
        unordered_map<string, string> owner;  // email -> the name on its account
        for (auto& acc : accounts)
            for (size_t j = 1; j < acc.size(); ++j) {
                if (!id.count(acc[j])) {
                    int node = id.size();  // read the size before operator[] inserts
                    id[acc[j]] = node;
                    parent.push_back(node);
                    sz.push_back(1);
                }
                owner[acc[j]] = acc[0];
            }

        for (auto& acc : accounts)
            for (size_t j = 2; j < acc.size(); ++j) unite(id[acc[1]], id[acc[j]]);

        // component root -> its emails. A set both sorts and dedups; the same email can appear in
        // several accounts, and even twice inside one account, and must be listed once.
        unordered_map<int, set<string>> comp;
        for (auto& [email, node] : id) comp[find(node)].insert(email);

        vector<vector<string>> out;
        out.reserve(comp.size());
        for (auto& [root, emails] : comp) {
            vector<string> row;
            row.reserve(emails.size() + 1);
            row.push_back(owner[*emails.begin()]);  // any email in the component has the name
            row.insert(row.end(), emails.begin(), emails.end());
            out.push_back(move(row));
        }
        return out;
    }
};

// ===== Approach 1: build the email graph explicitly and DFS each component.
// Same complexity, and it is the literal reading of the hint. Kept because it makes the "account
// is a clique of its emails" step visible, where the DSU version hides it in a chain of unions.
class SolutionDFS {
public:
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        unordered_map<string, vector<string>> adj;
        unordered_map<string, string> owner;
        for (auto& acc : accounts)
            for (size_t j = 1; j < acc.size(); ++j) {
                owner[acc[j]] = acc[0];
                adj[acc[j]];  // an account with one email is still a component of its own
                if (j > 1) {  // star around the first email, enough to connect the clique
                    adj[acc[1]].push_back(acc[j]);
                    adj[acc[j]].push_back(acc[1]);
                }
            }

        unordered_set<string> seen;
        vector<vector<string>> out;
        for (auto& [email, _] : adj) {
            if (seen.count(email)) continue;
            vector<string> stack{email}, found;
            seen.insert(email);
            while (!stack.empty()) {
                string cur = stack.back();
                stack.pop_back();
                found.push_back(cur);
                for (auto& nxt : adj[cur])
                    if (seen.insert(nxt).second) stack.push_back(nxt);
            }
            sort(found.begin(), found.end());
            found.erase(unique(found.begin(), found.end()), found.end());
            vector<string> row{owner[found[0]]};
            row.insert(row.end(), found.begin(), found.end());
            out.push_back(move(row));
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
namespace {
// rows come back in any order, so sort the outer list before comparing
vector<vector<string>> norm(vector<vector<string>> v) {
    sort(v.begin(), v.end());
    return v;
}

// every row must be name + strictly increasing emails, and the name must not be sorted in with them
void checkShape(const vector<vector<string>>& v) {
    for (const auto& row : v) {
        assert(row.size() >= 2);
        assert(row[0].find('@') == string::npos);  // element 0 is the name, not an email
        for (size_t i = 2; i < row.size(); ++i) assert(row[i - 1] < row[i]);
    }
}
}  // namespace

int main() {
    {  // sample 1: the two Johns sharing johnsmith@ merge; the third John and Mary do not
        vector<vector<string>> in{{"John", "johnsmith@mail.com", "john_newyork@mail.com"},
                                  {"John", "johnsmith@mail.com", "john00@mail.com"},
                                  {"Mary", "mary@mail.com"},
                                  {"John", "johnnybravo@mail.com"}};
        vector<vector<string>> want{
            {"John", "john00@mail.com", "john_newyork@mail.com", "johnsmith@mail.com"},
            {"John", "johnnybravo@mail.com"},
            {"Mary", "mary@mail.com"}};
        auto a = in, b = in;
        auto g1 = Solution().accountsMerge(a);
        auto g2 = SolutionDFS().accountsMerge(b);
        checkShape(g1);
        checkShape(g2);
        assert(norm(g1) == norm(want));
        assert(norm(g2) == norm(want));
    }
    {  // sample 2: nothing merges, and every row's emails need reordering
        vector<vector<string>> in{{"Gabe", "Gabe0@m.co", "Gabe3@m.co", "Gabe1@m.co"},
                                  {"Kevin", "Kevin3@m.co", "Kevin5@m.co", "Kevin0@m.co"},
                                  {"Ethan", "Ethan5@m.co", "Ethan4@m.co", "Ethan0@m.co"},
                                  {"Hanzo", "Hanzo3@m.co", "Hanzo1@m.co", "Hanzo0@m.co"},
                                  {"Fern", "Fern5@m.co", "Fern1@m.co", "Fern0@m.co"}};
        vector<vector<string>> want{{"Ethan", "Ethan0@m.co", "Ethan4@m.co", "Ethan5@m.co"},
                                    {"Fern", "Fern0@m.co", "Fern1@m.co", "Fern5@m.co"},
                                    {"Gabe", "Gabe0@m.co", "Gabe1@m.co", "Gabe3@m.co"},
                                    {"Hanzo", "Hanzo0@m.co", "Hanzo1@m.co", "Hanzo3@m.co"},
                                    {"Kevin", "Kevin0@m.co", "Kevin3@m.co", "Kevin5@m.co"}};
        auto a = in, b = in;
        assert(norm(Solution().accountsMerge(a)) == norm(want));
        assert(norm(SolutionDFS().accountsMerge(b)) == norm(want));
    }
    {  // transitive chain a-b, b-c, c-d. Accounts 1 and 4 share no email; a pairwise
        // account-vs-account merge misses them, union-find does not.
        vector<vector<string>> in{{"Al", "a@m.co", "b@m.co"},
                                  {"Al", "b@m.co", "c@m.co"},
                                  {"Al", "c@m.co", "d@m.co"}};
        vector<vector<string>> want{{"Al", "a@m.co", "b@m.co", "c@m.co", "d@m.co"}};
        auto a = in, b = in;
        assert(norm(Solution().accountsMerge(a)) == norm(want));
        assert(norm(SolutionDFS().accountsMerge(b)) == norm(want));
    }
    {  // the same chain fed in an order where the link arrives last, so the two halves are built
        // as separate components and then have to be joined
        vector<vector<string>> in{{"Al", "a@m.co", "b@m.co"},
                                  {"Al", "c@m.co", "d@m.co"},
                                  {"Al", "b@m.co", "c@m.co"}};
        vector<vector<string>> want{{"Al", "a@m.co", "b@m.co", "c@m.co", "d@m.co"}};
        auto a = in, b = in;
        assert(norm(Solution().accountsMerge(a)) == norm(want));
        assert(norm(SolutionDFS().accountsMerge(b)) == norm(want));
    }
    {  // identical names, zero shared emails: must stay as separate rows, both named the same
        vector<vector<string>> in{{"Sam", "s1@m.co"}, {"Sam", "s2@m.co"}, {"Sam", "s3@m.co"}};
        auto a = in, b = in;
        auto g = norm(Solution().accountsMerge(a));
        assert(g.size() == 3);
        assert(g == (vector<vector<string>>{
                        {"Sam", "s1@m.co"}, {"Sam", "s2@m.co"}, {"Sam", "s3@m.co"}}));
        assert(norm(SolutionDFS().accountsMerge(b)) == g);
    }
    {  // a lowercase name that sorts AFTER its emails. Sorting the whole row, name included,
        // passes both samples and puts the name last here.
        vector<vector<string>> in{{"zed", "a@m.co", "b@m.co"}};
        auto a = in, b = in;
        auto g1 = Solution().accountsMerge(a);
        auto g2 = SolutionDFS().accountsMerge(b);
        assert(g1 == (vector<vector<string>>{{"zed", "a@m.co", "b@m.co"}}));
        assert(g2 == g1);
    }
    {  // a repeated email inside one account, and one shared across accounts: listed once
        vector<vector<string>> in{{"Bo", "x@m.co", "x@m.co", "y@m.co"}, {"Bo", "y@m.co", "z@m.co"}};
        vector<vector<string>> want{{"Bo", "x@m.co", "y@m.co", "z@m.co"}};
        auto a = in, b = in;
        assert(norm(Solution().accountsMerge(a)) == norm(want));
        assert(norm(SolutionDFS().accountsMerge(b)) == norm(want));
    }
    {  // single account, single email (accounts[i].length >= 2, so one email is the minimum)
        vector<vector<string>> in{{"Ann", "ann@m.co"}};
        auto a = in;
        assert(Solution().accountsMerge(a) == (vector<vector<string>>{{"Ann", "ann@m.co"}}));
    }
    {  // randomized cross-check of the DSU against the DFS, with heavy email reuse so components
        // form and split unpredictably
        mt19937 rng(721);
        for (int t = 0; t < 300; ++t) {
            int k = 1 + rng() % 8;
            vector<vector<string>> in;
            for (int i = 0; i < k; ++i) {
                vector<string> acc{string(1, 'A' + (char)(rng() % 3))};  // only 3 distinct names
                int e = 1 + rng() % 4;
                for (int j = 0; j < e; ++j)
                    acc.push_back(string(1, 'a' + (char)(rng() % 6)) + "@m.co");
                in.push_back(acc);
            }
            // a person's accounts must all share one name, so relabel each component by its
            // first-seen name via the DFS answer; instead just check the two agree on emails
            auto a = in, b = in;
            auto g1 = norm(Solution().accountsMerge(a));
            auto g2 = norm(SolutionDFS().accountsMerge(b));
            vector<vector<string>> e1, e2;
            for (auto& r : g1) e1.push_back(vector<string>(r.begin() + 1, r.end()));
            for (auto& r : g2) e2.push_back(vector<string>(r.begin() + 1, r.end()));
            sort(e1.begin(), e1.end());
            sort(e2.begin(), e2.end());
            assert(e1 == e2);
            checkShape(g1);
            checkShape(g2);
        }
    }
    {  // stress at the stated limits: 1000 accounts of 10 emails. One long chain, so every account
        // links to the next and the whole thing is a single component of 9001 emails.
        int k = 1000;
        vector<vector<string>> in;
        for (int i = 0; i < k; ++i) {
            vector<string> acc{"Chain"};
            for (int j = 0; j < 10; ++j) acc.push_back("e" + to_string(i * 9 + j) + "@m.co");
            in.push_back(acc);  // e[9i+9] is e[9(i+1)+0], so consecutive accounts overlap by one
        }
        auto a = in;
        auto got = Solution().accountsMerge(a);
        assert(got.size() == 1);
        assert(got[0].size() == 1 + 9 * (k - 1) + 10);
        assert(got[0][0] == "Chain");
        for (size_t i = 2; i < got[0].size(); ++i) assert(got[0][i - 1] < got[0][i]);
    }
    {  // 1000 fully disjoint accounts stay 1000 rows
        vector<vector<string>> in;
        for (int i = 0; i < 1000; ++i)
            in.push_back({"P" + to_string(i), "u" + to_string(i) + "@m.co"});
        auto a = in;
        assert(Solution().accountsMerge(a).size() == 1000);
    }
    puts("accounts-merge: ok");
}
#endif
