// linked-list-cycle | LC 141 | Easy | https://leetcode.com/problems/linked-list-cycle/
// Approaches: 1) Floyd tortoise and hare O(n) time O(1) space  <- primary
#include <bits/stdc++.h>
using namespace std;

// Definition for singly-linked list (LeetCode supplies this in the editor).
struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};

// ===== Approach 1: Floyd's cycle detection. Time O(n), Space O(1). PRIMARY.
// Once both pointers are inside the cycle the gap between them shrinks by one every step, so they
// must land on the same node; no cycle means fast falls off the end first. Test fast and fast->next
// before stepping, otherwise a list of odd length dereferences null.
class Solution {
public:
    bool hasCycle(ListNode *head) {
        ListNode *slow = head, *fast = head;
        while (fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
            if (slow == fast) return true;
        }
        return false;
    }
};

#ifndef LEETCODE_SUBMIT
// The tests own their nodes in a deque, so nothing is new'd and nothing leaks; a deque never moves
// the elements already in it, so pointers taken from it stay valid as the list grows.
static deque<ListNode>& pool() { static deque<ListNode> p; return p; }
// pos == -1 means no cycle, otherwise the tail points back at index pos, exactly like the judge's input.
static ListNode* build(const vector<int>& v, int pos) {
    ListNode* head = nullptr;
    ListNode* tail = nullptr;
    vector<ListNode*> nodes;
    for (int x : v) {
        pool().emplace_back(x);
        ListNode* n = &pool().back();
        nodes.push_back(n);
        if (tail) tail->next = n; else head = n;
        tail = n;
    }
    if (pos >= 0 && tail) tail->next = nodes[pos];
    return head;
}
static void check(vector<int> v, int pos, bool want) {
    assert(Solution().hasCycle(build(v, pos)) == want);
}
int main() {
    check({3, 2, 0, -4}, 1, true);                           // sample 1
    check({1, 2}, 0, true);                                  // sample 2, two-node cycle
    check({1}, -1, false);                                   // sample 3, single node, no cycle
    check({}, -1, false);                                    // empty list
    check({1}, 0, true);                                     // self loop
    check({1, 2, 3, 4, 5}, -1, false);                       // odd length, fast must stop on null
    check({1, 2, 3, 4}, -1, false);                          // even length, fast must stop on null
    check({1, 2, 3, 4, 5}, 4, true);                         // cycle is just the tail node
    {                                                        // 10^4 nodes, long tail into a short cycle
        vector<int> big(10000);
        iota(big.begin(), big.end(), 0);
        assert(Solution().hasCycle(build(big, -1)) == false);
        assert(Solution().hasCycle(build(big, 9997)) == true);
        assert(Solution().hasCycle(build(big, 0)) == true);
    }
    puts("linked-list-cycle: ok");
}
#endif
