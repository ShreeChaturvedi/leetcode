// find-all-possible-recipes-from-given-supplies | LC 2115 | Medium
// https://leetcode.com/problems/find-all-possible-recipes-from-given-supplies/
// Approaches: 1) Kahn topological sort over ingredient -> recipe edges, O(V + E)  <- primary
//             2) repeat-until-stable relaxation, O(n * total ingredients), the obvious first answer
//             3) DFS with three-colour marking, cycles resolved as "not makeable"
// The graph is "ingredient enables recipe". indegree[r] = how many of r's ingredients are not
// already available. Anything an ingredient list names that is neither a supply nor a recipe can
// never become available, so it holds its recipe's indegree above zero forever, which is the same
// mechanism that kills a cycle. That is why plain Kahn needs no special cycle handling: whatever
// is still queued-out at the end is exactly the unmakeable set.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: Kahn's algorithm. Time O(V + E) string-hashing aside, Space O(V + E). PRIMARY.
// A recipe enters the queue when its last missing ingredient becomes available. Note the direction
// of the edges: from an ingredient to every recipe that needs it, so making a recipe decrements
// the indegree of its dependents. Ingredients that are supplies are simply not counted in the
// indegree at the start.
// The output order is the completion order, which is fine: "You may return the answer in any order".
class Solution {
public:
    vector<string> findAllRecipes(vector<string>& recipes, vector<vector<string>>& ingredients,
                                  vector<string>& supplies) {
        int n = recipes.size();
        unordered_set<string> have(supplies.begin(), supplies.end());
        unordered_map<string, int> recipeId;
        recipeId.reserve(n * 2);
        for (int i = 0; i < n; ++i) recipeId[recipes[i]] = i;

        vector<vector<int>> enables;                  // ingredient name -> recipe indices needing it
        unordered_map<string, int> slot;              // only for ingredients that are recipes
        vector<int> indeg(n, 0);
        for (int i = 0; i < n; ++i) {
            for (const string& ing : ingredients[i]) {
                if (have.count(ing)) continue;        // already on hand, costs nothing
                ++indeg[i];
                auto it = recipeId.find(ing);
                if (it == recipeId.end()) continue;   // never obtainable; indeg[i] stays > 0 forever
                auto [pos, inserted] = slot.try_emplace(ing, (int)enables.size());
                if (inserted) enables.emplace_back();
                enables[pos->second].push_back(i);
            }
        }

        queue<int> q;
        for (int i = 0; i < n; ++i) if (indeg[i] == 0) q.push(i);
        vector<string> made;
        while (!q.empty()) {
            int i = q.front(); q.pop();
            made.push_back(recipes[i]);
            auto it = slot.find(recipes[i]);          // who was waiting on this recipe?
            if (it == slot.end()) continue;
            for (int j : enables[it->second])
                if (--indeg[j] == 0) q.push(j);
        }
        return made;
    }
};

// ===== Approach 2: relax until nothing changes. Time O(n * sum|ingredients[i]|), Space O(V).
// Kept for the derivation: it is the answer everyone writes first, and with n <= 100 and
// ingredient lists <= 100 it is about 10^6 string lookups, so it also passes. Each full sweep
// makes at least one new recipe or stops, hence at most n sweeps.
// It is also the honest way to see why a SINGLE sweep is wrong. All three official examples list
// the recipes in dependency order (bread before sandwich before burger), so a single pass over
// `recipes` accepts every sample and still fails the moment the input is listed in reverse.
// SolutionOnePassWRONG below is that bug, with the separating input in the tests.
class SolutionRelax {
public:
    vector<string> findAllRecipes(vector<string>& recipes, vector<vector<string>>& ingredients,
                                  vector<string>& supplies) {
        unordered_set<string> have(supplies.begin(), supplies.end());
        int n = recipes.size();
        vector<char> made(n, 0);
        vector<string> out;
        for (bool changed = true; changed;) {
            changed = false;
            for (int i = 0; i < n; ++i) {
                if (made[i]) continue;
                bool ok = true;
                for (const string& ing : ingredients[i]) if (!have.count(ing)) { ok = false; break; }
                if (!ok) continue;
                made[i] = 1;
                have.insert(recipes[i]);
                out.push_back(recipes[i]);
                changed = true;
            }
        }
        return out;
    }
};

// ===== Approach 3: memoized DFS with three-colour marking. Time O(V + E), Space O(V + E).
// The recursion is the natural "can I make X?" question, and the grey colour is mandatory: two
// recipes that list each other would otherwise recurse forever. Grey means "currently being
// resolved on this stack", and meeting grey resolves to false, which is the correct answer for a
// dependency cycle.
class SolutionDFS {
public:
    vector<string> findAllRecipes(vector<string>& recipes, vector<vector<string>>& ingredients,
                                  vector<string>& supplies) {
        have.insert(supplies.begin(), supplies.end());
        int n = recipes.size();
        for (int i = 0; i < n; ++i) idx[recipes[i]] = i;
        ing = &ingredients;
        state.assign(n, 0);                            // 0 white, 1 grey (on stack), 2 black
        ok.assign(n, 0);
        vector<string> out;
        for (int i = 0; i < n; ++i) if (can(i)) out.push_back(recipes[i]);
        return out;
    }
private:
    unordered_set<string> have;
    unordered_map<string, int> idx;
    vector<vector<string>>* ing = nullptr;
    vector<char> state, ok;

    bool can(int i) {
        if (state[i] == 1) return false;               // cycle: cannot bootstrap itself
        if (state[i] == 2) return ok[i];
        state[i] = 1;
        bool res = true;
        for (const string& s : (*ing)[i]) {
            if (have.count(s)) continue;
            auto it = idx.find(s);
            if (it == idx.end() || !can(it->second)) { res = false; break; }
        }
        state[i] = 2;
        ok[i] = res;
        return res;
    }
};

// ===== WRONG on purpose: one sweep over `recipes` in the given order, no re-check.
// Passes all three official examples because each of them lists dependencies before dependents.
class SolutionOnePassWRONG {
public:
    vector<string> findAllRecipes(vector<string>& recipes, vector<vector<string>>& ingredients,
                                  vector<string>& supplies) {
        unordered_set<string> have(supplies.begin(), supplies.end());
        vector<string> out;
        for (size_t i = 0; i < recipes.size(); ++i) {
            bool ok = true;
            for (const string& s : ingredients[i]) if (!have.count(s)) { ok = false; break; }
            if (ok) { have.insert(recipes[i]); out.push_back(recipes[i]); }
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static vector<string> sorted(vector<string> v) { sort(v.begin(), v.end()); return v; }

// The answer is order-insensitive, so sort both sides. Runs all three correct implementations.
static void check(vector<string> recipes, vector<vector<string>> ingredients,
                  vector<string> supplies, vector<string> want) {
    want = sorted(move(want));
    assert(sorted(Solution().findAllRecipes(recipes, ingredients, supplies)) == want);
    assert(sorted(SolutionRelax().findAllRecipes(recipes, ingredients, supplies)) == want);
    assert(sorted(SolutionDFS().findAllRecipes(recipes, ingredients, supplies)) == want);
}
int main() {
    check({"bread"}, {{"yeast", "flour"}}, {"yeast", "flour", "corn"}, {"bread"});          // sample 1
    check({"bread", "sandwich"}, {{"yeast", "flour"}, {"bread", "meat"}},
          {"yeast", "flour", "meat"}, {"bread", "sandwich"});                               // sample 2
    check({"bread", "sandwich", "burger"},
          {{"yeast", "flour"}, {"bread", "meat"}, {"sandwich", "meat", "bread"}},
          {"yeast", "flour", "meat"}, {"bread", "sandwich", "burger"});                     // sample 3

    {   // SEPARATING CASE for the one-sweep bug: sample 2 with the recipes listed backwards.
        // Both are makeable, but a single pass sees "sandwich" before "bread" exists.
        vector<string> r{"sandwich", "bread"};
        vector<vector<string>> ing{{"bread", "meat"}, {"yeast", "flour"}};
        vector<string> sup{"yeast", "flour", "meat"};
        check(r, ing, sup, {"bread", "sandwich"});
        assert(sorted(SolutionOnePassWRONG().findAllRecipes(r, ing, sup)) == vector<string>{"bread"});
    }
    {   // a longer reversed chain: r9 needs r8 needs ... needs r0 needs a supply. One sweep in
        // this order makes exactly one recipe; the correct answer is all ten.
        vector<string> r, want;
        vector<vector<string>> ing;
        for (int i = 9; i >= 0; --i) {
            r.push_back("r" + to_string(i));
            ing.push_back({i == 0 ? string("base") : "r" + to_string(i - 1)});
            want.push_back("r" + to_string(i));
        }
        vector<string> sup{"base"};
        check(r, ing, sup, want);
        assert(SolutionOnePassWRONG().findAllRecipes(r, ing, sup) == vector<string>{"r0"});
    }

    // cycle: "the statement says two recipes may contain each other". Neither is makeable, and a
    // memoized DFS without the grey colour would recurse forever here. No sample covers this.
    check({"a", "b"}, {{"b"}, {"a"}}, {"x"}, {});
    // self-referential recipe
    check({"a"}, {{"a"}}, {"a2"}, {});
    // a cycle that a makeable recipe depends on: nothing escapes
    check({"a", "b", "c"}, {{"b"}, {"a"}, {"a", "z"}}, {"z"}, {});
    // an ingredient that is neither supply nor recipe blocks its recipe only
    check({"a", "b"}, {{"ghost"}, {"flour"}}, {"flour"}, {"b"});
    // nothing is makeable at all
    check({"a"}, {{"q"}}, {"z"}, {});
    // every recipe makeable directly from supplies, n = 1 lower bound included
    check({"a"}, {{"s"}}, {"s"}, {"a"});

    {   // n = 100 at the stated limit, a reversed dependency chain 100 deep. Kahn must be linear
        // and the DFS must not blow the stack.
        vector<string> r, want;
        vector<vector<string>> ing;
        for (int i = 99; i >= 0; --i) {
            r.push_back("r" + to_string(i));
            ing.push_back({i == 0 ? string("base") : "r" + to_string(i - 1)});
            want.push_back("r" + to_string(i));
        }
        check(r, ing, {"base"}, want);
    }
    {   // 100 recipes each listing 100 ingredients: 50 makeable, 50 poisoned by one ghost each
        vector<string> sup, r, want;
        vector<vector<string>> ing;
        for (int i = 0; i < 100; ++i) sup.push_back("s" + to_string(i));
        for (int i = 0; i < 100; ++i) {
            r.push_back("r" + to_string(i));
            vector<string> row(sup.begin(), sup.end());
            if (i % 2) row[0] = "ghost" + to_string(i);
            else want.push_back("r" + to_string(i));
            ing.push_back(row);
        }
        check(r, ing, sup, want);
    }
    puts("find-all-possible-recipes-from-given-supplies: ok");
}
#endif
