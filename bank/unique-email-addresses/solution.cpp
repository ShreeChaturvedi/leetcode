// unique-email-addresses | LC 929 | Easy | https://leetcode.com/problems/unique-email-addresses/
// Approaches: 1) one-pass state machine, normalize into a scratch buffer, hash set  <- primary
//             2) split at '@' with find/substr, then clean the local part
// The trap: '.' and '+' are only special in the LOCAL part. "testemail+david@lee.tcode.com" keeps
// the dot in its domain, which is exactly why example 1 answers 2 and not 1.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: single left-to-right pass. Before '@': skip '.', and once a '+' is seen skip
// everything until '@'. After '@': copy verbatim. Time O(total chars), Space O(total chars).
// PRIMARY.
class Solution {
public:
    int numUniqueEmails(vector<string>& emails) {
        unordered_set<string> seen;
        seen.reserve(emails.size() * 2);
        string cur;
        for (const string& e : emails) {
            cur.clear();
            cur.reserve(e.size());
            bool inDomain = false, skipLocal = false;
            for (char c : e) {
                if (inDomain) { cur.push_back(c); continue; }
                if (c == '@') { inDomain = true; cur.push_back(c); continue; }
                if (skipLocal) continue;          // past the first '+', nothing counts
                if (c == '+') { skipLocal = true; continue; }
                if (c == '.') continue;           // dots vanish in the local part only
                cur.push_back(c);
            }
            seen.insert(cur);
        }
        return (int)seen.size();
    }
};

// ===== Approach 2: the same rules spelled out with find/substr. Slower (extra temporaries) but it
// is the version that reads like the statement. Time O(total chars), Space O(total chars).
class SolutionSubstr {
public:
    int numUniqueEmails(vector<string>& emails) {
        unordered_set<string> seen;
        for (const string& e : emails) {
            size_t at = e.find('@');
            string local = e.substr(0, at);
            string domain = e.substr(at);  // keeps the '@', dots inside it are significant
            size_t plus = local.find('+');
            if (plus != string::npos) local.resize(plus);
            local.erase(remove(local.begin(), local.end(), '.'), local.end());
            seen.insert(local + domain);
        }
        return (int)seen.size();
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    // sample 1: the third address differs only by a dot in the DOMAIN, so it must stay distinct
    {
        vector<string> e{"test.email+alex@leetcode.com", "test.e.mail+bob.cathy@leetcode.com",
                         "testemail+david@lee.tcode.com"};
        assert(Solution().numUniqueEmails(e) == 2);
        assert(SolutionSubstr().numUniqueEmails(e) == 2);
    }
    // sample 2: all distinct
    {
        vector<string> e{"a@leetcode.com", "b@leetcode.com", "c@leetcode.com"};
        assert(Solution().numUniqueEmails(e) == 3);
        assert(SolutionSubstr().numUniqueEmails(e) == 3);
    }
    // single email, the stated lower bound
    {
        vector<string> e{"a.b.c+ignored@x.com"};
        assert(Solution().numUniqueEmails(e) == 1);
        assert(SolutionSubstr().numUniqueEmails(e) == 1);
    }
    // only the FIRST '+' matters; later '+' and '.' after it are part of the ignored tail
    {
        vector<string> e{"my+na.me+more@x.com", "my@x.com"};
        assert(Solution().numUniqueEmails(e) == 1);
        assert(SolutionSubstr().numUniqueEmails(e) == 1);
    }
    // the naive "strip dots and plus tails everywhere" answer collapses these to one; correct is 2
    {
        vector<string> e{"a@b.c.com", "a@bc.com"};
        assert(Solution().numUniqueEmails(e) == 2);
        assert(SolutionSubstr().numUniqueEmails(e) == 2);
    }
    // all identical after normalization
    {
        vector<string> e{"ab@q.com", "a.b@q.com", "a.b+z@q.com", "ab+@q.com"};
        assert(Solution().numUniqueEmails(e) == 1);
        assert(SolutionSubstr().numUniqueEmails(e) == 1);
    }
    // 100 emails, the stated upper bound, all distinct
    {
        vector<string> e;
        for (int i = 0; i < 100; ++i) e.push_back("u" + to_string(i) + ".x+tag@mail.com");
        assert(Solution().numUniqueEmails(e) == 100);
        assert(SolutionSubstr().numUniqueEmails(e) == 100);
    }
    puts("unique-email-addresses: ok");
}
#endif
