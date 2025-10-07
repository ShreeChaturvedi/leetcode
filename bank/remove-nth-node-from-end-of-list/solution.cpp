// remove-nth-node-from-end-of-list | LC 19 | Medium | https://leetcode.com/problems/remove-nth-node-from-end-of-list/
// Approaches: 1) one pass, two pointers n apart, dummy head O(n)  <- primary  2) two passes, count
// the length first. Same O(n) but two traversals; the follow-up explicitly asks for one pass.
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

// ===== Approach 1: two pointers a gap of n apart, one pass. Time O(n), Space O(1). PRIMARY.
// Start both at a dummy in front of head, push fast n+1 steps, then walk together: when fast hits
// null, slow sits on the node BEFORE the target. The dummy is what makes removing the head itself
// (n == length) need no special case.
class Solution {
public:
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        ListNode dummy(0, head);
        ListNode *fast = &dummy, *slow = &dummy;
        for (int i = 0; i <= n; ++i) fast = fast->next;   // gap of n+1 nodes
        while (fast) { fast = fast->next; slow = slow->next; }
        slow->next = slow->next->next;                    // unlink the target
        return dummy.next;
    }
};

// ===== Approach 2: measure, then walk to length - n. Time O(n) in two passes, Space O(1).
// The straightforward version, and the one to reach for when the list length is already known.
// The same dummy trick keeps "remove the head" from being a special case.
class SolutionTwoPass {
public:
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        int len = 0;
        for (ListNode* p = head; p; p = p->next) ++len;
        ListNode dummy(0, head);
        ListNode* before = &dummy;
        for (int i = 0; i < len - n; ++i) before = before->next;
        before->next = before->next->next;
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
static void check(vector<int> in, int n) {
    vector<int> want = in;
    want.erase(want.end() - n);
    assert(dump(Solution().removeNthFromEnd(build(in), n)) == want);
    assert(dump(SolutionTwoPass().removeNthFromEnd(build(in), n)) == want);
}
int main() {
    check({1, 2, 3, 4, 5}, 2);                               // sample 1, middle node
    check({1}, 1);                                           // sample 2, list becomes empty
    check({1, 2}, 1);                                        // sample 3, drop the tail
    check({1, 2}, 2);                                        // drop the head, why the dummy exists
    check({1, 2, 3, 4, 5}, 5);                               // n == length, head again
    check({1, 2, 3, 4, 5}, 1);                               // n == 1, tail again
    {                                                        // n at the stated limit of 30 nodes
        vector<int> big(30);
        iota(big.begin(), big.end(), 1);
        for (int n = 1; n <= 30; ++n) check(big, n);         // every position, head to tail
    }
    puts("remove-nth-node-from-end-of-list: ok");
}
#endif
