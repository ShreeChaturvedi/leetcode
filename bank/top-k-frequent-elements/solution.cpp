// top-k-frequent-elements | LC 347 | Medium | https://leetcode.com/problems/top-k-frequent-elements/
// Approaches: 1) sort by count O(n log n)  2) min-heap of size k O(n log k)
//             3) bucket sort by frequency O(n)  <- primary
// C++ only: the heap version is a plain priority_queue, no decrease-key trickery, so
// Python's heapq would express the same algorithm line for line.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 3: bucket sort on frequency. Time O(n), Space O(n). PRIMARY.
// A frequency is at most n, so index buckets BY frequency: bucket[f] holds every value seen
// f times. Walk buckets from high f down and take the first k. That is the follow-up's
// "better than O(n log n)" answer: no comparison sort anywhere.
class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> freq;                       // value -> count
        freq.reserve(nums.size() * 2);
        for (int x : nums) ++freq[x];

        vector<vector<int>> bucket(nums.size() + 1);         // bucket[f], f in [0, n]
        for (auto& [val, f] : freq) bucket[f].push_back(val);

        vector<int> out;
        out.reserve(k);
        for (int f = (int)nums.size(); f >= 1 && (int)out.size() < k; --f)
            for (int val : bucket[f]) {
                out.push_back(val);
                if ((int)out.size() == k) break;
            }
        return out;
    }
};

// ===== Approach 2: min-heap capped at k. Time O(n log k), Space O(n).
// Keep the k largest counts by pushing everything and popping the smallest whenever the
// heap exceeds k. Beats a full sort when k << distinct count, and is the version to reach
// for when the counts arrive as a stream and you cannot size buckets up front.
class SolutionHeap {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> freq;
        for (int x : nums) ++freq[x];

        // greater<> makes this a MIN-heap on count, so top() is the weakest survivor.
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
        for (auto& [val, f] : freq) {
            pq.push({f, val});
            if ((int)pq.size() > k) pq.pop();
        }
        vector<int> out;
        while (!pq.empty()) { out.push_back(pq.top().second); pq.pop(); }
        return out;
    }
};

// ===== Approach 1: count, then sort the distinct values by count. Time O(n log n), Space O(n).
// The baseline the follow-up explicitly asks you to beat.
class SolutionSort {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> freq;
        for (int x : nums) ++freq[x];
        vector<pair<int, int>> v(freq.begin(), freq.end());
        nth_element(v.begin(), v.begin() + k - 1, v.end(),
                    [](auto& a, auto& b) { return a.second > b.second; });
        vector<int> out;
        for (int i = 0; i < k; ++i) out.push_back(v[i].first);
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
// "You may return the answer in any order" and the answer is guaranteed unique, so sort to compare.
static void check(vector<int> nums, int k, vector<int> want) {
    sort(want.begin(), want.end());
    for (auto got : {Solution().topKFrequent(nums, k),
                     SolutionHeap().topKFrequent(nums, k),
                     SolutionSort().topKFrequent(nums, k)}) {
        sort(got.begin(), got.end());
        assert(got == want);
    }
}
int main() {
    check({1, 1, 1, 2, 2, 3}, 2, {1, 2});                    // sample 1
    check({1}, 1, {1});                                      // sample 2: single element
    check({1, 2, 1, 2, 1, 2, 3, 1, 3, 2}, 2, {1, 2});        // sample 3
    check({1, 1, 1, 2, 2, 3}, 3, {1, 2, 3});                 // k == number of distinct values
    check({-10000, -10000, 10000}, 1, {-10000});             // value-range boundaries, negatives
    check({4, 4, 4, 4}, 1, {4});                             // all identical: one bucket at f == n
    check({7, 7, 8, 8, 9}, 2, {7, 8});                       // ties above the cut, unique answer
    {                                                        // n = 1e5: bucket[] must be sized n+1
        vector<int> big;                                     // and the top value has f == n/2
        big.reserve(100000);
        for (int i = 0; i < 50000; ++i) big.push_back(0);
        for (int i = 0; i < 50000; ++i) big.push_back(i % 10000 + 1);
        auto got = Solution().topKFrequent(big, 1);
        assert((got == vector<int>{0}));
    }
    puts("top-k-frequent-elements: ok");
}
#endif
