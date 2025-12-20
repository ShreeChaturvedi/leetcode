// swap-nodes-in-pairs | LC 24 | Medium | https://leetcode.com/problems/swap-nodes-in-pairs/
// Approaches: 1) iterative relink behind a dummy head, O(n) time O(1) space  <- primary
//             2) recursion, O(n) time O(n) stack
// 0 <= n <= 100, 0 <= val <= 100. The statement forbids swapping VALUES, so both approaches move
// pointers only and the tests below check node identity, not just the value sequence.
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

// ===== Approach 1: dummy head + three-pointer relink. Time O(n), Space O(1). PRIMARY.
// The dummy exists because the head itself moves: without it the first pair needs its own case.
// Each step holds prev -> a -> b -> rest and rewrites it to prev -> b -> a -> rest, then advances
// prev to a, which is now the tail of the swapped pair. The loop guard needs BOTH prev->next and
// prev->next->next, so an odd trailing node is simply left alone.
class Solution {
public:
    ListNode* swapPairs(ListNode* head) {
        ListNode dummy(0, head);
        ListNode* prev = &dummy;
        while (prev->next && prev->next->next) {
            ListNode* a = prev->next;
            ListNode* b = a->next;
            a->next = b->next;      // a now points past the pair
            b->next = a;            // b leads
            prev->next = b;         // splice the swapped pair back in
            prev = a;               // a is the pair's tail
        }
        return dummy.next;
    }
};

// ===== Approach 2: recursion. Time O(n), Space O(n) call stack.
// swapPairs(list) = second node, then first node, then swapPairs(rest). Base case covers both the
// empty list and the odd trailing node. Safe here only because n <= 100.
class SolutionRecursive {
public:
    ListNode* swapPairs(ListNode* head) {
        if (!head || !head->next) return head;
        ListNode* b = head->next;
        head->next = swapPairs(b->next);
        b->next = head;
        return b;
    }
};

#ifndef LEETCODE_SUBMIT
static deque<ListNode>& pool() { static deque<ListNode> p; return p; }   // deque: pointers stay valid
static ListNode* build(const vector<int>& v, vector<ListNode*>& nodes) {
    ListNode* head = nullptr;
    ListNode** tail = &head;
    nodes.clear();
    for (int x : v) { pool().emplace_back(x); *tail = &pool().back(); nodes.push_back(*tail); tail = &(*tail)->next; }
    return head;
}
static vector<int> dumpVals(const ListNode* h) {
    vector<int> v;
    for (; h; h = h->next) v.push_back(h->val);
    return v;
}
static vector<const ListNode*> dumpPtrs(const ListNode* h) {
    vector<const ListNode*> v;
    for (; h; h = h->next) v.push_back(h);
    return v;
}
// Runs both approaches and checks the value sequence AND that the returned list is exactly the
// original nodes permuted (no node copied, no value written).
static void check(const vector<int>& in, const vector<int>& want) {
    vector<size_t> perm;                                     // expected node order by original index
    for (size_t i = 0; i + 1 < in.size(); i += 2) { perm.push_back(i + 1); perm.push_back(i); }
    if (in.size() % 2) perm.push_back(in.size() - 1);
    for (int which = 0; which < 2; ++which) {
        vector<ListNode*> nodes;
        ListNode* h = build(in, nodes);
        ListNode* out = which ? SolutionRecursive().swapPairs(h) : Solution().swapPairs(h);
        assert(dumpVals(out) == want);
        vector<const ListNode*> got = dumpPtrs(out), expect;
        for (size_t i : perm) expect.push_back(nodes[i]);
        assert(got == expect);                               // nodes moved, values untouched
    }
}
int main() {
    check({1,2,3,4}, {2,1,4,3});     // sample 1
    check({}, {});                   // sample 2, empty list is in range
    check({1}, {1});                 // sample 3, single node
    check({1,2,3}, {2,1,3});         // sample 4, odd length leaves the tail alone
    check({1,2}, {2,1});             // exactly one pair
    check({0,0,0,0}, {0,0,0,0});     // val 0 is legal; identity check still catches a wrong relink
    check({7,7,8,8,9}, {7,7,8,8,9}); // equal values within pairs: only the pointer test can fail here

    {   // n at the stated limit of 100 nodes, and one under it so the odd case hits the limit too
        vector<int> in, want;
        for (int i = 0; i < 100; ++i) in.push_back(i % 101);
        want = in;
        for (size_t i = 0; i + 1 < want.size(); i += 2) swap(want[i], want[i + 1]);
        check(in, want);
        in.pop_back();
        want = in;
        for (size_t i = 0; i + 1 < want.size(); i += 2) swap(want[i], want[i + 1]);
        check(in, want);
    }
    puts("swap-nodes-in-pairs: ok");
}
#endif
