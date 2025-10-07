// reorder-list | LC 143 | Medium | https://leetcode.com/problems/reorder-list/
// Approaches: 1) find middle + reverse second half + weave, O(n) time O(1) space  <- primary
// 2) index every node into a vector, then two pointers, O(n) space. Easier to get right, and the
// step that shows why reversing the back half is the trick that removes the extra memory.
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

// ===== Approach 1: split, reverse, weave. Time O(n), Space O(1). PRIMARY.
// L0 -> Ln -> L1 -> Ln-1 -> ... needs the list walked from both ends, which a singly-linked list
// cannot do, so reverse the back half and walk both halves forward. Starting fast at head->next puts
// slow on the last node of the FIRST half for both parities, so the odd middle stays in front.
class Solution {
public:
    void reorderList(ListNode* head) {
        if (!head || !head->next) return;
        ListNode *slow = head, *fast = head->next;
        while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }

        ListNode* second = slow->next;
        slow->next = nullptr;                        // cut, otherwise the weave loops forever
        ListNode* prev = nullptr;
        while (second) { ListNode* nxt = second->next; second->next = prev; prev = second; second = nxt; }

        ListNode* first = head;
        while (prev) {                               // the back half is never longer than the front
            ListNode *n1 = first->next, *n2 = prev->next;
            first->next = prev;
            prev->next = n1;
            first = n1;
            prev = n2;
        }
    }
};

// ===== Approach 2: collect the nodes, relink from both ends. Time O(n), Space O(n).
// Random access is all the problem really wants, so buy it with a vector. Terminating the final
// node is the part everyone forgets; without it the list keeps its old forward links and cycles.
class SolutionVector {
public:
    void reorderList(ListNode* head) {
        vector<ListNode*> nodes;
        for (ListNode* p = head; p; p = p->next) nodes.push_back(p);
        if (nodes.empty()) return;
        int i = 0, j = (int)nodes.size() - 1;
        while (i < j) {
            nodes[i]->next = nodes[j];
            ++i;
            if (i == j) break;
            nodes[j]->next = nodes[i];
            --j;
        }
        nodes[i]->next = nullptr;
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
// The expected order, built independently: take from the front and the back alternately.
static vector<int> woven(const vector<int>& v) {
    vector<int> w;
    for (int i = 0, j = (int)v.size() - 1; i <= j; ++i, --j) {
        w.push_back(v[i]);
        if (i != j) w.push_back(v[j]);
    }
    return w;
}
static void check(vector<int> in) {
    { ListNode* h = build(in); Solution().reorderList(h); assert(dump(h) == woven(in)); }
    { ListNode* h = build(in); SolutionVector().reorderList(h); assert(dump(h) == woven(in)); }
}
int main() {
    check({1, 2, 3, 4});                                     // sample 1, even length
    check({1, 2, 3, 4, 5});                                  // sample 2, odd length, middle stays put
    check({1});                                              // single node, untouched
    check({1, 2});                                           // two nodes, untouched
    check({1, 2, 3});                                        // shortest case that actually moves a node
    check({9, 9, 9, 9});                                     // duplicates
    {                                                        // n at the stated limit, 5 * 10^4 nodes
        vector<int> big(50000);
        iota(big.begin(), big.end(), 1);
        check(big);
    }
    puts("reorder-list: ok");
}
#endif
