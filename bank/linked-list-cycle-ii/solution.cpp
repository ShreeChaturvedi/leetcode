// linked-list-cycle-ii | LC 142 | Medium | https://leetcode.com/problems/linked-list-cycle-ii/
// Approaches: 1) hash set of visited nodes O(n) space  2) Floyd, two phases, O(1) space <- primary
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

// ===== Approach 2: Floyd's cycle detection, then walk to the entry. Time O(n), Space O(1). PRIMARY.
// Phase 1: slow +1, fast +2 until they meet inside the cycle (or fast falls off, no cycle).
// Phase 2: let F be the distance head -> entry, a the distance entry -> meeting point, C the cycle
// length. When they meet, slow has walked F + a and fast 2(F + a), and the extra F + a the fast
// pointer covered is a whole number of laps: F + a = kC, so F = kC - a. Walking F steps from the
// head and F steps from the meeting point therefore lands on the entry at the same time. Reset one
// pointer to the head and advance both one step at a time; where they meet is the answer.
class Solution {
public:
    ListNode* detectCycle(ListNode* head) {
        ListNode *slow = head, *fast = head;
        while (fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
            if (slow == fast) {                       // meeting point, somewhere in the cycle
                ListNode* p = head;
                while (p != slow) { p = p->next; slow = slow->next; }
                return p;                             // entry node
            }
        }
        return nullptr;                               // fast ran off the end: no cycle
    }
};

// ===== Approach 1: remember every node visited. Time O(n), Space O(n).
// The obvious answer and a fine one; it just fails the O(1) memory follow-up. Note it hashes the
// pointer, not the value: equal values are not the same node.
class SolutionSet {
public:
    ListNode* detectCycle(ListNode* head) {
        unordered_set<ListNode*> seen;
        for (ListNode* p = head; p; p = p->next)
            if (!seen.insert(p).second) return p;     // first node seen twice is the entry
        return nullptr;
    }
};

#ifndef LEETCODE_SUBMIT
// Build a list from vals and connect the tail to index pos (pos < 0 means no cycle).
// nodes comes back filled so tests can compare pointer identity and free the memory afterwards.
static ListNode* build(const vector<int>& vals, int pos, vector<ListNode*>& nodes) {
    nodes.clear();
    for (int v : vals) nodes.push_back(new ListNode(v));
    for (size_t i = 0; i + 1 < nodes.size(); ++i) nodes[i]->next = nodes[i + 1];
    if (pos >= 0 && !nodes.empty()) nodes.back()->next = nodes[pos];
    return nodes.empty() ? nullptr : nodes[0];
}
static void destroy(vector<ListNode*>& nodes) {
    for (ListNode* p : nodes) delete p;               // owns every node, cycle or not
    nodes.clear();
}
static void check(const vector<int>& vals, int pos) {
    vector<ListNode*> nodes;
    ListNode* head = build(vals, pos, nodes);
    ListNode* want = pos >= 0 && !nodes.empty() ? nodes[pos] : nullptr;
    assert(Solution().detectCycle(head) == want);
    assert(SolutionSet().detectCycle(head) == want);
    destroy(nodes);
}
int main() {
    check({3, 2, 0, -4}, 1);                          // sample 1
    check({1, 2}, 0);                                 // sample 2: cycle back to the head
    check({1}, -1);                                   // sample 3: single node, no cycle
    check({}, -1);                                    // empty list
    check({1}, 0);                                    // self loop: node points at itself
    check({1, 2, 3, 4, 5}, 4);                        // cycle is the single last node
    check({7, 7, 7, 7}, 2);                           // equal values: identity, not value, decides
    check({1, 2, 3, 4, 5, 6, 7}, -1);                 // plain list, fast must fall off cleanly
    check({1, 2, 3, 4, 5, 6}, 3);                     // tail half is the cycle
    {                                                 // every (n, pos) pair up to n = 12
        for (int n = 1; n <= 12; ++n) {
            vector<int> vals(n);
            iota(vals.begin(), vals.end(), 0);
            for (int pos = -1; pos < n; ++pos) check(vals, pos);
        }
    }
    {                                                 // n at the stated limit, entry near the front
        vector<int> vals(10000);
        iota(vals.begin(), vals.end(), 0);
        vector<ListNode*> nodes;
        ListNode* head = build(vals, 1, nodes);
        assert(Solution().detectCycle(head) == nodes[1]);
        destroy(nodes);
    }
    puts("linked-list-cycle-ii: ok");
}
#endif
