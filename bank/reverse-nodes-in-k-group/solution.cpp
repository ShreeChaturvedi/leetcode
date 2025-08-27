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
