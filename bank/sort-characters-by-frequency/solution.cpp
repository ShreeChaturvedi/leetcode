// sort-characters-by-frequency | LC 451 | Medium | https://leetcode.com/problems/sort-characters-by-frequency/
// Approaches: 1) count + sort the distinct chars O(n + k log k)  2) bucket by count O(n) <- primary
//             3) max-heap on (count, char) O(n + k log k)
// Constraints: 1 <= s.length <= 5*10^5, s is upper/lowercase letters and digits, so k <= 62 distinct.
// Any ordering of equal-frequency characters is accepted, which is why the tests check properties.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: bucket sort on the count. Time O(n), Space O(n). PRIMARY.
// A count can never exceed n, so bucket[c] = chars appearing exactly c times is an array of size n+1.
// Walking it from n down to 1 gives descending frequency without ever comparing two counts.
class Solution {
public:
    string frequencySort(string s) {
        int n = s.size();
        array<int, 128> cnt{};
        for (unsigned char c : s) ++cnt[c];
        vector<vector<char>> bucket(n + 1);
        for (int c = 0; c < 128; ++c)
            if (cnt[c]) bucket[cnt[c]].push_back((char)c);
        string out;
        out.reserve(n);
        for (int f = n; f >= 1; --f)
            for (char c : bucket[f]) out.append(f, c);
        return out;
    }
};

// ===== Approach 1: count, then sort the distinct characters by count. Time O(n + k log k), Space O(k).
// k <= 62 here so the log factor is noise, but the bucket version is the one that stays O(n) when the
// alphabet is large (words instead of characters).
class SolutionSort {
public:
    string frequencySort(string s) {
        array<int, 128> cnt{};
        for (unsigned char c : s) ++cnt[c];
        vector<pair<int, char>> v;                        // (count, char)
        for (int c = 0; c < 128; ++c)
            if (cnt[c]) v.push_back({cnt[c], (char)c});
        sort(v.begin(), v.end(), greater<>());
        string out;
        out.reserve(s.size());
        for (auto& [f, c] : v) out.append(f, c);
        return out;
    }
};

// ===== Approach 3: max-heap. Time O(n + k log k), Space O(k).
// Same complexity as sorting; worth keeping because it is the shape you want when you only need the
// top few characters rather than all of them.
class SolutionHeap {
public:
    string frequencySort(string s) {
        array<int, 128> cnt{};
        for (unsigned char c : s) ++cnt[c];
        priority_queue<pair<int, char>> pq;
        for (int c = 0; c < 128; ++c)
            if (cnt[c]) pq.push({cnt[c], (char)c});
        string out;
        out.reserve(s.size());
        while (!pq.empty()) {
            auto [f, c] = pq.top(); pq.pop();
            out.append(f, c);
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
// Equal-frequency characters may come out in any order, so assert the properties the judge checks
// instead of one exact string: same multiset of characters, one contiguous run per character, run
// lengths non-increasing.
static void checkValid(const string& s) {
    for (const string& got : {Solution().frequencySort(s), SolutionSort().frequencySort(s),
                              SolutionHeap().frequencySort(s)}) {
        string a = got, b = s;
        sort(a.begin(), a.end());
        sort(b.begin(), b.end());
        assert(a == b);                                   // same characters, same counts
        set<char> seen;
        int prevLen = INT_MAX;
        for (size_t i = 0; i < got.size();) {
            size_t j = i;
            while (j < got.size() && got[j] == got[i]) ++j;
            assert(seen.insert(got[i]).second);           // this character has not appeared before
            int len = (int)(j - i);
            assert(len <= prevLen);                       // frequencies descend
            prevLen = len;
            i = j;
        }
    }
}
static void checkExact(const string& s, const string& want) {   // only for inputs with no frequency ties
    assert(Solution().frequencySort(s) == want);
    assert(SolutionSort().frequencySort(s) == want);
    assert(SolutionHeap().frequencySort(s) == want);
}
int main() {
    checkValid("tree");                                   // sample 1: "eert" or "eetr", both accepted
    checkValid("cccaaa");                                 // sample 2: c and a tie at 3
    checkValid("Aabb");                                   // sample 3: case matters, 'A' != 'a'
    checkExact("aaabbc", "aaabbc");                       // 3/2/1, no ties, so the answer is unique
    checkExact("a", "a");                                 // single character
    checkExact("aa1bbb2222", "2222bbbaa1");               // digits and letters mixed, counts 4/3/2/1, no ties
    checkValid("zzzzz");                                  // all the same character
    checkValid("abcdefghij");                             // all frequency 1, every permutation is valid
    {   // stated limit: 5*10^5 characters. The bucket array is size n+1, so this also proves it is not
        // quadratic in n and that a single character taking the whole string is fine.
        string big(500000, 'q');
        for (int i = 0; i < 100000; ++i) big[i] = 'a' + (i % 26);
        checkValid(big);
        string mono(500000, 'x');
        checkExact(mono, mono);
    }
    puts("sort-characters-by-frequency: ok");
}
#endif
