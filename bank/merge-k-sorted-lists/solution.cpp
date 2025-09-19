// merge-k-sorted-lists | LC 23 | Hard | https://leetcode.com/problems/merge-k-sorted-lists/
// Approaches: 1) min-heap over the k list heads, O(N log k)  <- primary
#include <bits/stdc++.h>
using namespace std;

// Definition for singly-linked list (LeetCode supplies this in the editor).
struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

// ===== Approach 1: min-heap of the current head of each list. Time O(N log k), Space O(k). PRIMARY.
// N is the total node count, k the number of lists. Only k candidates can be smallest at any moment,
// so the heap holds k pointers, never N. Push the successor as soon as a node is popped. Skip the
// null lists on the way in; LeetCode passes empty lists inside a non-empty vector.
class Solution {
public:
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        auto worse = [](const ListNode* a, const ListNode* b) { return a->val > b->val; };
        priority_queue<ListNode*, vector<ListNode*>, decltype(worse)> pq(worse);
        for (ListNode* l : lists) if (l) pq.push(l);
        ListNode dummy;
        ListNode* tail = &dummy;
        while (!pq.empty()) {
            ListNode* n = pq.top();
            pq.pop();
            if (n->next) pq.push(n->next);
            tail->next = n;
            tail = n;
        }
        tail->next = nullptr;              // the last node still points into its old list
        return dummy.next;
    }
};

#ifndef LEETCODE_SUBMIT
// The tests own their nodes in a deque, so nothing is new'd and nothing leaks; a deque never moves
// the elements already in it, so pointers taken from it stay valid as the list grows.
static deque<ListNode>& pool() { static deque<ListNode> p; return p; }
static ListNode* build(const vector<int>& v) {
    ListNode* head = nullptr;
    ListNode** tail = &head;
    for (int x : v) { pool().emplace_back(x); *tail = &pool().back(); tail = &(*tail)->next; }
    return head;
}
static vector<int> dump(const ListNode* h) {
    vector<int> v;
    for (; h; h = h->next) v.push_back(h->val);
    return v;
}
static vector<ListNode*> buildAll(const vector<vector<int>>& vs) {
    vector<ListNode*> r;
    for (const auto& v : vs) r.push_back(build(v));
    return r;
}
static vector<int> flatSorted(const vector<vector<int>>& vs) {
    vector<int> all;
    for (const auto& v : vs) all.insert(all.end(), v.begin(), v.end());
    sort(all.begin(), all.end());
    return all;
}
static void check(vector<vector<int>> vs) {
    vector<int> want = flatSorted(vs);
    { auto ls = buildAll(vs); assert(dump(Solution().mergeKLists(ls)) == want); }
}
int main() {
    check({{1, 4, 5}, {1, 3, 4}, {2, 6}});                   // sample 1
    check({});                                               // sample 2, no lists at all
    check({{}});                                             // sample 3, one empty list
    check({{}, {}, {}});                                     // all lists empty
    check({{1}});                                            // single list, single node
    check({{}, {2, 3}, {}, {1}});                            // empty lists interleaved with real ones
    check({{-10000, 0}, {-9999, 10000}, {0, 0}});            // duplicates across lists, value bounds
    check({{1, 2, 3, 4, 5, 6, 7, 8}, {}, {}});               // one list carries everything
    {                                                        // 10^4 nodes over 100 lists, round robin
        vector<vector<int>> vs(100);
        for (int i = 0; i < 10000; ++i) vs[i % 100].push_back(i);
        check(vs);
    }
    {                                                        // k at 10^4 with one node each
        vector<vector<int>> vs;
        for (int i = 0; i < 10000; ++i) vs.push_back({10000 - i});
        check(vs);
    }
    puts("merge-k-sorted-lists: ok");
}
#endif
