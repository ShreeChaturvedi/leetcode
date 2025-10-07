// merge-two-sorted-lists | LC 21 | Easy | https://leetcode.com/problems/merge-two-sorted-lists/
// Approaches: 1) iterative splice with a dummy head O(n+m)  <- primary  2) recursive, O(n+m) stack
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

// ===== Approach 1: dummy head, splice nodes in place. Time O(n+m), Space O(1). PRIMARY.
// The dummy removes the "is this the first node" special case: tail always exists. No node is
// allocated, the two inputs are relinked, and the leftover tail is attached whole.
class Solution {
public:
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        ListNode dummy;
        ListNode* tail = &dummy;
        while (list1 && list2) {
            if (list1->val <= list2->val) { tail->next = list1; list1 = list1->next; }
            else                          { tail->next = list2; list2 = list2->next; }
            tail = tail->next;
        }
        tail->next = list1 ? list1 : list2;      // one list is empty, splice the rest of the other
        return dummy.next;
    }
};

// ===== Approach 2: recursion. Time O(n+m), Space O(n+m) for the call stack.
// The smaller head, followed by the merge of what is left. Four lines, and it is the shape you reuse
// inside merge-k's divide and conquer. Only safe because LC 21 caps each list at 50 nodes.
class SolutionRecursive {
public:
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        if (!list1) return list2;
        if (!list2) return list1;
        if (list1->val <= list2->val) { list1->next = mergeTwoLists(list1->next, list2); return list1; }
        list2->next = mergeTwoLists(list1, list2->next);
        return list2;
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
static void check(vector<int> a, vector<int> b) {
    vector<int> want;
    merge(a.begin(), a.end(), b.begin(), b.end(), back_inserter(want));
    assert(dump(Solution().mergeTwoLists(build(a), build(b))) == want);
    assert(dump(SolutionRecursive().mergeTwoLists(build(a), build(b))) == want);
}
int main() {
    check({1, 2, 4}, {1, 3, 4});                             // sample 1
    check({}, {});                                           // sample 2, both empty
    check({}, {0});                                          // sample 3, one empty
    check({5}, {});                                          // the other empty
    check({1, 1, 1}, {1, 1});                                // all equal, ties must not lose a node
    check({-100, -50, 0}, {1, 2, 100});                      // disjoint ranges, negatives
    check({1, 2, 3}, {4, 5, 6});                             // one list drains first
    {                                                        // both at the stated limit of 50 nodes
        vector<int> a, b;
        for (int i = 0; i < 50; ++i) { a.push_back(2 * i - 100); b.push_back(2 * i - 99); }
        check(a, b);
    }
    puts("merge-two-sorted-lists: ok");
}
#endif
