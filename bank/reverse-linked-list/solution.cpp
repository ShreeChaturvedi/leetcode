// reverse-linked-list | LC 206 | Easy | https://leetcode.com/problems/reverse-linked-list/
// Approaches: 1) iterative three-pointer O(n) time O(1) space  <- primary  2) recursive, O(n) stack
// No brute force here: there is nothing to optimize away from, the iterative version IS the answer.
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

// ===== Approach 1: iterative, prev/curr/next. Time O(n), Space O(1). PRIMARY.
// Save next before overwriting curr->next, or the rest of the list is unreachable. prev ends on the
// old tail, which is the new head.
class Solution {
public:
    ListNode* reverseList(ListNode* head) {
        ListNode* prev = nullptr;
        while (head) {
            ListNode* nxt = head->next;
            head->next = prev;
            prev = head;
            head = nxt;
        }
        return prev;
    }
};

// ===== Approach 2: recursion. Time O(n), Space O(n) for the call stack.
// Reverse the tail, then flip the one link this frame owns: head->next->next = head. The returned
// head comes from the base case and is passed up untouched. n <= 5000 keeps the stack safe here;
// on a list with no length bound this is the version that blows up.
class SolutionRecursive {
public:
    ListNode* reverseList(ListNode* head) {
        if (!head || !head->next) return head;
        ListNode* newHead = reverseList(head->next);
        head->next->next = head;
        head->next = nullptr;                 // the old head becomes the new tail
        return newHead;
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
static void check(vector<int> in) {
    vector<int> want(in.rbegin(), in.rend());
    assert(dump(Solution().reverseList(build(in))) == want);
    assert(dump(SolutionRecursive().reverseList(build(in))) == want);
}
int main() {
    check({1, 2, 3, 4, 5});                                  // sample 1
    check({1, 2});                                           // sample 2
    check({});                                               // sample 3, empty list
    check({7});                                              // single node, head is also the tail
    check({4, 4, 4});                                        // duplicates
    {                                                        // n at the stated limit, 5000 nodes
        vector<int> big(5000);
        iota(big.begin(), big.end(), -2500);
        check(big);
    }
    puts("reverse-linked-list: ok");
}
#endif
