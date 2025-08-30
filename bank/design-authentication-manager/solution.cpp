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
