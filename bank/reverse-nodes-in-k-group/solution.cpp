// reverse-nodes-in-k-group | LC 25 | Hard | https://leetcode.com/problems/reverse-nodes-in-k-group/
// Approaches: 1) iterative, dummy head + per-group splice O(n) time O(1) space <- primary
//             2) recursive, reverse the head group then attach the recursed tail O(n) time O(n/k) stack
// Constraints: 1 <= n <= 5000, 1 <= k <= n. A trailing group of fewer than k nodes stays as-is.
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

// ===== Approach 1: iterative. Time O(n), Space O(1). PRIMARY.
// groupPrev is the last node of the already-finished part. Walk k steps to find kth; if we fall off
// the end the remainder is short and must be left alone. Reversing with `prev` seeded to groupNext
// (not nullptr) wires the group's new tail straight to the rest of the list in one pass.
class Solution {
public:
    ListNode* reverseKGroup(ListNode* head, int k) {
        if (!head || k <= 1) return head;
        ListNode dummy(0, head);
        ListNode* groupPrev = &dummy;
        while (true) {
            ListNode* kth = groupPrev;
            for (int i = 0; i < k && kth; ++i) kth = kth->next;
            if (!kth) break;                              // fewer than k nodes left, done
            ListNode* groupNext = kth->next;
            ListNode* prev = groupNext;                   // seed: old head ends up pointing here
            ListNode* cur = groupPrev->next;
            while (cur != groupNext) {
                ListNode* nxt = cur->next;
                cur->next = prev;
                prev = cur;
                cur = nxt;
            }
            ListNode* newGroupPrev = groupPrev->next;     // old head is the new tail of this group
            groupPrev->next = kth;                        // kth is the new head of this group
            groupPrev = newGroupPrev;
        }
        return dummy.next;
    }
};

// ===== Approach 2: recursion. Time O(n), Space O(n/k) stack.
// Check that k nodes exist first (return head untouched otherwise), recurse on the (k+1)th, then
// reverse exactly k nodes with `prev` seeded to the already-solved suffix.
class SolutionRecursive {
public:
    ListNode* reverseKGroup(ListNode* head, int k) {
        ListNode* node = head;
        for (int i = 0; i < k; ++i) {
            if (!node) return head;                       // short tail, leave it
            node = node->next;
        }
        ListNode* prev = reverseKGroup(node, k);          // suffix, already reversed group-wise
        ListNode* cur = head;
        for (int i = 0; i < k; ++i) {
            ListNode* nxt = cur->next;
            cur->next = prev;
            prev = cur;
            cur = nxt;
        }
        return prev;
    }
};

#ifndef LEETCODE_SUBMIT
static ListNode* build(const vector<int>& v) {
    ListNode dummy;
    ListNode* tail = &dummy;
    for (int x : v) { tail->next = new ListNode(x); tail = tail->next; }
    return dummy.next;
}
static vector<int> dump(ListNode* head) {                 // also a cycle guard: a botched splice loops
    vector<int> out;
    for (int guard = 0; head; head = head->next) {
        out.push_back(head->val);
        assert(++guard <= 200000 && "cycle in the result list");
    }
    return out;
}
static void freeList(ListNode* head) {
    while (head) { ListNode* nxt = head->next; delete head; head = nxt; }
}
static void check(vector<int> in, int k, vector<int> want) {
    ListNode* a = build(in);
    ListNode* ra = Solution().reverseKGroup(a, k);
    assert(dump(ra) == want);
    freeList(ra);
    ListNode* b = build(in);
    ListNode* rb = SolutionRecursive().reverseKGroup(b, k);
    assert(dump(rb) == want);
    freeList(rb);
}
int main() {
    check({1, 2, 3, 4, 5}, 2, {2, 1, 4, 3, 5});           // sample 1: odd tail of 1 stays put
    check({1, 2, 3, 4, 5}, 3, {3, 2, 1, 4, 5});           // sample 2: tail of 2 < k stays put
    check({1, 2, 3, 4, 5}, 1, {1, 2, 3, 4, 5});           // k = 1 is the identity
    check({1, 2, 3, 4, 5}, 5, {5, 4, 3, 2, 1});           // k = n, one full reversal
    check({1}, 1, {1});                                    // single node
    check({1, 2, 3, 4}, 2, {2, 1, 4, 3});                  // n divisible by k, no leftover
    check({1, 2, 3, 4, 5, 6, 7}, 3, {3, 2, 1, 6, 5, 4, 7});// two groups plus a leftover
    {   // n at the stated limit, k = 3. Catches an O(n^2) group walk and, for the recursive version,
        // confirms 5000/3 frames of depth are fine.
        int n = 5000, k = 3;
        vector<int> in(n), want(n);
        iota(in.begin(), in.end(), 1);
        for (int g = 0; g + k <= n; g += k)
            for (int i = 0; i < k; ++i) want[g + i] = in[g + k - 1 - i];
        for (int i = n - n % k; i < n; ++i) want[i] = in[i];
        check(in, k, want);
    }
    {   // k = n at the limit: one giant reversal
        int n = 5000;
        vector<int> in(n);
        iota(in.begin(), in.end(), 1);
        vector<int> want(in.rbegin(), in.rend());
        check(in, n, want);
    }
    puts("reverse-nodes-in-k-group: ok");
}
#endif
