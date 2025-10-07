// design-authentication-manager | LC 1797 | Medium | https://leetcode.com/problems/design-authentication-manager/
// Approaches: 1) hash map tokenId -> expiry, O(1) generate/renew, O(t) count <- primary
//             2) hash map + expiry-ordered map, O(log t) writes, O(log t) count with lazy eviction
// The rule that decides every edge case: if a token expires at time t and an action happens at time t,
// the expiration happens FIRST. So "unexpired at currentTime" means expiry > currentTime, strictly.
// renew on an unknown or already-expired token is a no-op.
// Constraints: 1 <= timeToLive <= 10^8, 1 <= currentTime <= 10^8, tokenId is 1-5 lowercase letters,
// generate is always called with a fresh tokenId, at most 2000 calls total.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: one hash map. generate/renew O(1), countUnexpiredTokens O(t). PRIMARY.
// With <= 2000 calls the linear count is free, and nothing beats it for clarity.
class AuthenticationManager {
public:
    AuthenticationManager(int timeToLive) : ttl(timeToLive) {}

    void generate(string tokenId, int currentTime) {
        expiry[tokenId] = currentTime + ttl;
    }

    void renew(string tokenId, int currentTime) {
        auto it = expiry.find(tokenId);
        if (it == expiry.end() || it->second <= currentTime) return;   // absent or already expired
        it->second = currentTime + ttl;
    }

    int countUnexpiredTokens(int currentTime) {
        int n = 0;
        for (auto& [id, e] : expiry) n += (e > currentTime);
        return n;
    }

private:
    int ttl;
    unordered_map<string, int> expiry;                    // tokenId -> time it dies
};

// ===== Approach 2: hash map + a multiset-like index keyed by expiry, so counting is not O(t).
// Time O(log t) per op amortized, Space O(t). Every write also inserts (expiry, tokenId) into an ordered
// set; a count first drops every entry with expiry <= currentTime (each entry is dropped once, so the
// eviction is amortized O(1) per insert) and then returns the size. Worth it when tokens are many and
// counts are frequent, which is the real-world version of this problem.
// Caveat: dropping expired entries is only safe if currentTime never goes backwards. Approach 1 makes
// no such assumption, which is why it is the one to submit.
class AuthenticationManagerOrdered {
public:
    AuthenticationManagerOrdered(int timeToLive) : ttl(timeToLive) {}

    void generate(string tokenId, int currentTime) {
        erase(tokenId);
        int e = currentTime + ttl;
        expiry[tokenId] = e;
        byExpiry.insert({e, tokenId});
    }

    void renew(string tokenId, int currentTime) {
        auto it = expiry.find(tokenId);
        if (it == expiry.end() || it->second <= currentTime) return;
        byExpiry.erase({it->second, tokenId});
        it->second = currentTime + ttl;
        byExpiry.insert({it->second, tokenId});
    }

    int countUnexpiredTokens(int currentTime) {
        while (!byExpiry.empty() && byExpiry.begin()->first <= currentTime) {
            expiry.erase(byExpiry.begin()->second);
            byExpiry.erase(byExpiry.begin());
        }
        return byExpiry.size();
    }

private:
    void erase(const string& tokenId) {
        auto it = expiry.find(tokenId);
        if (it == expiry.end()) return;
        byExpiry.erase({it->second, tokenId});
        expiry.erase(it);
    }
    int ttl;
    unordered_map<string, int> expiry;
    set<pair<int, string>> byExpiry;                      // (expiry, tokenId), soonest first
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // Example 1 from the statement, replayed operation by operation.
        // ["AuthenticationManager","renew","generate","countUnexpiredTokens","generate","renew","renew","countUnexpiredTokens"]
        // [[5],["aaa",1],["aaa",2],[6],["bbb",7],["aaa",8],["bbb",10],[15]]
        // -> [null,null,null,1,null,null,null,0]
        AuthenticationManager m(5);
        m.renew("aaa", 1);                        // no token "aaa" yet, no-op
        m.generate("aaa", 2);                     // "aaa" expires at 7
        assert(m.countUnexpiredTokens(6) == 1);   // 7 > 6, still alive
        m.generate("bbb", 7);                     // "bbb" expires at 12
        m.renew("aaa", 8);                        // "aaa" died at 7, no-op
        m.renew("bbb", 10);                       // alive at 10, now expires at 15
        assert(m.countUnexpiredTokens(15) == 0);  // expiry 15 is NOT > 15, so it is already gone
    }
    {   // the boundary the statement calls out: expiration at time t beats any action at time t
        AuthenticationManager m(5);
        m.generate("aaa", 1);                     // expires at 6
        assert(m.countUnexpiredTokens(5) == 1);
        m.renew("aaa", 6);                        // exactly at expiry: too late, no-op
        assert(m.countUnexpiredTokens(6) == 0);
    }
    {   // renewing one tick earlier keeps the token alive
        AuthenticationManager m(5);
        m.generate("aaa", 1);                     // expires at 6
        m.renew("aaa", 5);                        // alive, now expires at 10
        assert(m.countUnexpiredTokens(6) == 1);
        assert(m.countUnexpiredTokens(9) == 1);
        assert(m.countUnexpiredTokens(10) == 0);
    }
    {   // many tokens, staggered expiries, plus a renew that revives one past the others
        AuthenticationManager m(3);
        for (int i = 0; i < 5; ++i) m.generate(string(1, 'a' + i), 1 + i);   // expire at 4,5,6,7,8
        assert(m.countUnexpiredTokens(3) == 5);   // all five still alive
        assert(m.countUnexpiredTokens(4) == 4);   // "a" expires exactly at 4, so it is already gone
        assert(m.countUnexpiredTokens(7) == 1);   // only "e" (expiry 8) is left
        assert(m.countUnexpiredTokens(8) == 0);
        m.renew("a", 8);                          // long dead, no-op
        assert(m.countUnexpiredTokens(8) == 0);
    }
    {   // the two implementations must agree over a long randomized operation stream
        mt19937 rng(20260726);
        const int ttl = 7;
        AuthenticationManager a(ttl);
        AuthenticationManagerOrdered b(ttl);
        int t = 1, made = 0;
        for (int op = 0; op < 2000; ++op) {
            t += rng() % 4;                       // currentTime is non-decreasing in the judge's data
            int which = rng() % 3;
            string id = string(1, 'a' + rng() % 6) + string(1, 'a' + rng() % 6);
            if (which == 0 && made < 600) { a.generate(id, t); b.generate(id, t); ++made; }
            else if (which == 1) { a.renew(id, t); b.renew(id, t); }
            else assert(a.countUnexpiredTokens(t) == b.countUnexpiredTokens(t));
        }
    }
    puts("design-authentication-manager: ok");
}
#endif
