// analyze-user-website-visit-pattern | LC 1152 | Medium (premium)
// https://leetcode.com/problems/analyze-user-website-visit-pattern/
// Approaches: 1) per-user chronological list, dedupe the 3-sequences a user contributes, count
//                users per pattern, O(sum over users of k^3)  <- primary
//             2) enumerate every pattern over the distinct websites and greedily subsequence-match
//                it against each user, used as an independent reference
// Three rules decide this problem, and each of them is a place solutions go wrong:
//   ORDER      The tuples arrive in arbitrary order. Sort each user's visits by timestamp before
//              enumerating anything. Both official examples happen to be given already sorted, so
//              a solution that skips the sort passes them and fails the judge.
//   DEDUPE     "the score is the number of USERS", not the number of index triples. A user with
//              visits a,b,c,c produces the 3-sequence (a,b,c) twice; it must count once. Neither
//              official example has a user producing the same 3-sequence twice, so this is not
//              separated by the samples either. SolutionCountTriplesWRONG below is that bug.
//   TIE-BREAK  Ties go to the lexicographically smallest PATTERN, meaning the vector of three
//              strings compared element by element, not the three strings glued together.
//              SolutionConcatTieWRONG below is that bug.
// n <= 50 total visits, so a single user has at most 50 of them and C(50,3) = 19600 triples. The
// cubic enumeration is not a compromise here, it is the intended solution.
#include <bits/stdc++.h>
using namespace std;

using Pattern = array<string, 3>;

// ===== Approach 1: per-user triples into a per-user set, then count users per pattern.
// Time O(sum over users of k^3) with k the visit count of that user, Space O(same). PRIMARY.
// The per-user `set<Pattern>` is the dedupe. Emitting into a `map<Pattern,int>` (ordered, not
// unordered) is what makes the tie-break free: iterating it walks patterns in exactly the
// lexicographic order the statement asks for, so keeping the first strict maximum is the answer.
class Solution {
public:
    vector<string> mostVisitedPattern(vector<string>& username, vector<int>& timestamp,
                                      vector<string>& website) {
        int n = username.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        // Sort by timestamp; stable, so two visits by one user sharing a timestamp keep their
        // input order. The constraints only make the (user, timestamp, website) triple unique, so
        // that collision is not formally excluded, and there is no rule in the statement to break
        // it with. Input order is the only deterministic choice available.
        stable_sort(idx.begin(), idx.end(),
                    [&](int a, int b) { return timestamp[a] < timestamp[b]; });

        unordered_map<string, vector<string>> visits;     // user -> websites, chronological
        for (int i : idx) visits[username[i]].push_back(website[i]);

        map<Pattern, int> score;                          // ordered: lexicographic by construction
        for (auto& [user, w] : visits) {
            int k = w.size();
            if (k < 3) continue;
            set<Pattern> seen;                            // one user contributes each pattern once
            for (int a = 0; a < k; ++a)
                for (int b = a + 1; b < k; ++b)
                    for (int c = b + 1; c < k; ++c)
                        seen.insert({w[a], w[b], w[c]});
            for (const Pattern& p : seen) ++score[p];
        }

        Pattern best{};
        int bestScore = -1;
        for (const auto& [p, s] : score)
            if (s > bestScore) { bestScore = s; best = p; }   // strict >: first key wins ties
        return {best[0], best[1], best[2]};
    }
};

// ===== Approach 2: enumerate patterns, subsequence-match each user. Reference implementation.
// Time O(W^3 * n) with W the number of distinct websites (W <= n <= 50), Space O(n).
// Deliberately shares no logic with approach 1: it never builds a triple from indices, it asks the
// statement's question directly ("did this user visit a, then b, then c?") with a greedy left-to-
// right match, which is the standard subsequence test. Slower and not the answer to submit, but it
// is the thing worth diffing against, because the two get the dedupe and the tie-break right for
// completely different reasons - here dedupe is automatic (each user is asked once per pattern)
// and the tie-break comes from iterating the sorted website list.
class SolutionEnumerate {
public:
    vector<string> mostVisitedPattern(vector<string>& username, vector<int>& timestamp,
                                      vector<string>& website) {
        int n = username.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        stable_sort(idx.begin(), idx.end(),
                    [&](int a, int b) { return timestamp[a] < timestamp[b]; });

        map<string, vector<string>> visits;
        for (int i : idx) visits[username[i]].push_back(website[i]);

        vector<string> sites(website.begin(), website.end());
        sort(sites.begin(), sites.end());
        sites.erase(unique(sites.begin(), sites.end()), sites.end());

        Pattern best{};
        int bestScore = -1;
        for (const string& a : sites)                     // sorted, so the first strict max is
            for (const string& b : sites)                 // the lexicographically smallest pattern
                for (const string& c : sites) {
                    int s = 0;
                    for (auto& [user, w] : visits) s += hasSubsequence(w, a, b, c);
                    if (s > bestScore) { bestScore = s; best = {a, b, c}; }
                }
        return {best[0], best[1], best[2]};
    }
private:
    static bool hasSubsequence(const vector<string>& w, const string& a, const string& b,
                               const string& c) {
        int need = 0;
        const string* pat[3] = {&a, &b, &c};
        for (const string& x : w) {
            if (x == *pat[need] && ++need == 3) return true;
        }
        return false;
    }
};

// ===== WRONG on purpose: counts index triples instead of distinct users. Passes both official
// examples because no user in them produces the same 3-sequence twice.
class SolutionCountTriplesWRONG {
public:
    vector<string> mostVisitedPattern(vector<string>& username, vector<int>& timestamp,
                                      vector<string>& website) {
        int n = username.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        stable_sort(idx.begin(), idx.end(),
                    [&](int a, int b) { return timestamp[a] < timestamp[b]; });
        unordered_map<string, vector<string>> visits;
        for (int i : idx) visits[username[i]].push_back(website[i]);

        map<Pattern, int> score;
        for (auto& [user, w] : visits) {
            int k = w.size();
            for (int a = 0; a < k; ++a)
                for (int b = a + 1; b < k; ++b)
                    for (int c = b + 1; c < k; ++c)
                        ++score[{w[a], w[b], w[c]}];       // no per-user set
        }
        Pattern best{};
        int bestScore = -1;
        for (const auto& [p, s] : score) if (s > bestScore) { bestScore = s; best = p; }
        return {best[0], best[1], best[2]};
    }
};

// ===== WRONG on purpose: breaks ties on the three website names concatenated with no separator.
// Passes both official examples. Concatenating with a separator that sorts below 'a' (a comma, a
// space) would actually be correct; it is the bare join that loses the boundaries.
class SolutionConcatTieWRONG {
public:
    vector<string> mostVisitedPattern(vector<string>& username, vector<int>& timestamp,
                                      vector<string>& website) {
        int n = username.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        stable_sort(idx.begin(), idx.end(),
                    [&](int a, int b) { return timestamp[a] < timestamp[b]; });
        unordered_map<string, vector<string>> visits;
        for (int i : idx) visits[username[i]].push_back(website[i]);

        map<Pattern, int> score;
        for (auto& [user, w] : visits) {
            int k = w.size();
            set<Pattern> seen;
            for (int a = 0; a < k; ++a)
                for (int b = a + 1; b < k; ++b)
                    for (int c = b + 1; c < k; ++c) seen.insert({w[a], w[b], w[c]});
            for (const Pattern& p : seen) ++score[p];
        }
        Pattern best{};
        int bestScore = -1;
        string bestKey;
        for (const auto& [p, s] : score) {
            string key = p[0] + p[1] + p[2];               // the bug
            if (s > bestScore || (s == bestScore && key < bestKey))
                { bestScore = s; bestKey = key; best = p; }
        }
        return {best[0], best[1], best[2]};
    }
};

#ifndef LEETCODE_SUBMIT
static vector<string> both(vector<string> u, vector<int> t, vector<string> w) {
    vector<string> a = Solution().mostVisitedPattern(u, t, w);
    assert(SolutionEnumerate().mostVisitedPattern(u, t, w) == a);
    return a;
}
int main() {
    {   // sample 1: joe and mary both did home -> about -> career
        vector<string> u{"joe", "joe", "joe", "james", "james", "james", "james",
                         "mary", "mary", "mary"};
        vector<int> t{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
        vector<string> w{"home", "about", "career", "home", "cart", "maps", "home",
                         "home", "about", "career"};
        assert((both(u, t, w) == vector<string>{"home", "about", "career"}));
    }
    {   // sample 2: ("a","b","a") and ("a","b","c") both score 1, lexicographic tie-break
        vector<string> u{"ua", "ua", "ua", "ub", "ub", "ub"};
        vector<int> t{1, 2, 3, 4, 5, 6};
        vector<string> w{"a", "b", "a", "a", "b", "c"};
        assert((both(u, t, w) == vector<string>{"a", "b", "a"}));
    }
    {   // minimum input: one user, exactly three visits, one possible pattern
        assert((both({"x", "x", "x"}, {5, 1, 3}, {"c", "a", "b"}) ==
                vector<string>{"a", "b", "c"}));
    }
    {   // SEPARATING CASE for skipping the sort. Chronological order is a, b, c; the input lists
        // them as c, a, b. Reading the input order gives ("c","a","b").
        vector<string> u{"x", "x", "x"}, w{"c", "a", "b"};
        vector<int> t{3, 1, 2};
        assert((both(u, t, w) == vector<string>{"a", "b", "c"}));
        vector<string> unsorted{w[0], w[1], w[2]};          // what an unsorted scan would emit
        assert((unsorted != vector<string>{"a", "b", "c"}));
    }
    {   // one user visiting the same site three times: ("p","p","p") is a legal pattern
        assert((both({"x", "x", "x"}, {1, 2, 3}, {"p", "p", "p"}) ==
                vector<string>{"p", "p", "p"}));
    }
    {   // a user with only two visits contributes nothing
        vector<string> u{"a", "a", "b", "b", "b"}, w{"z", "z", "m", "n", "o"};
        vector<int> t{1, 2, 3, 4, 5};
        assert((both(u, t, w) == vector<string>{"m", "n", "o"}));
    }

    {   // SEPARATING CASE for counting triples instead of users. u3's visits a,b,c,c yield the
        // 3-sequence (a,b,c) from two different index triples. Correct: (d,e,f) scores 2 (two
        // users) and (a,b,c) scores 1. Counting triples ties them at 2 and the lexicographic
        // tie-break then hands back (a,b,c).
        vector<string> u{"u1", "u1", "u1", "u2", "u2", "u2", "u3", "u3", "u3", "u3"};
        vector<int> t{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
        vector<string> w{"d", "e", "f", "d", "e", "f", "a", "b", "c", "c"};
        assert((both(u, t, w) == vector<string>{"d", "e", "f"}));
        assert((SolutionCountTriplesWRONG().mostVisitedPattern(u, t, w) ==
                vector<string>{"a", "b", "c"}));
    }
    {   // SEPARATING CASE for the bare-concatenation tie-break. Two patterns, each scoring 1:
        //   A = ("ab","a","z")  concatenates to "abaz"
        //   B = ("a","bz","a")  concatenates to "abza"
        // "abaz" < "abza", so the concatenating version returns A. Element-wise, "a" < "ab", so
        // the correct answer is B.
        vector<string> u{"u1", "u1", "u1", "u2", "u2", "u2"};
        vector<int> t{1, 2, 3, 4, 5, 6};
        vector<string> w{"ab", "a", "z", "a", "bz", "a"};
        assert((both(u, t, w) == vector<string>{"a", "bz", "a"}));
        assert((SolutionConcatTieWRONG().mostVisitedPattern(u, t, w) ==
                vector<string>{"ab", "a", "z"}));
    }

    {   // randomized differential check: the triple-enumeration and the pattern-enumeration
        // implementations must agree on every input, including the tie-break.
        mt19937 rng(1152);
        const char* names[] = {"a", "ab", "b", "ba", "z", "zz"};
        for (int trial = 0; trial < 400; ++trial) {
            int n = 3 + rng() % 12;
            int users = 1 + rng() % 3;
            vector<string> u(n), w(n);
            vector<int> t(n);
            vector<int> perm(n);
            iota(perm.begin(), perm.end(), 1);
            shuffle(perm.begin(), perm.end(), rng);         // distinct, shuffled timestamps
            bool ok = false;
            for (int i = 0; i < n; ++i) {
                u[i] = "u" + to_string(rng() % users);
                w[i] = names[rng() % 6];
                t[i] = perm[i];
            }
            for (int i = 0; i < n && !ok; ++i) {            // need a user with >= 3 visits
                int c = 0;
                for (int j = 0; j < n; ++j) c += (u[j] == u[i]);
                ok = c >= 3;
            }
            if (!ok) continue;
            both(u, t, w);
        }
    }
    {   // n at the stated limit of 50, all of it one user: C(50,3) = 19600 triples
        const int n = 50;
        vector<string> u(n, "solo"), w(n);
        vector<int> t(n);
        mt19937 rng(3);
        for (int i = 0; i < n; ++i) { t[i] = i + 1; w[i] = string(1, char('a' + rng() % 4)); }
        vector<string> got = both(u, t, w);
        assert(got.size() == 3);
    }
    puts("analyze-user-website-visit-pattern: ok");
}
#endif
