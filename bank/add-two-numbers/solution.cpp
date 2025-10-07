// add-two-numbers | LC 2 | Medium | https://leetcode.com/problems/add-two-numbers/
// Approaches: 1) one pass with a dummy head and a carry  <- primary  2) recursive, same recurrence
// Each list has 1..100 nodes, digits 0..9, no leading zeros except the number 0 itself. Digits are
// stored LEAST significant first, which is the point: you add left to right and the carry flows the
// same direction, so no reversal and no big-integer conversion is needed (100 digits overflows every
// built-in type anyway).
#include <bits/stdc++.h>
using namespace std;

// LeetCode supplies this definition in the editor.
struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

// ===== Approach 1: one pass, dummy head, carry. Time O(max(m, n)), Space O(1) beyond the output. PRIMARY.
// The loop condition includes `carry`, which is what handles 5 + 5 -> [0,1]: the final carry needs
// its own node after both lists are exhausted.
class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode dummy;                        // avoids a special case for the first node
        ListNode* tail = &dummy;
        int carry = 0;
        while (l1 || l2 || carry) {
            int sum = carry;
            if (l1) { sum += l1->val; l1 = l1->next; }
            if (l2) { sum += l2->val; l2 = l2->next; }
            carry = sum / 10;                  // sum <= 9 + 9 + 1 = 19, so carry is 0 or 1
            tail->next = new ListNode(sum % 10);
            tail = tail->next;
        }
        return dummy.next;
    }
};

// ===== Approach 2: recursion carrying the carry down. Time O(max(m, n)), Space O(max(m, n)) stack.
// Same recurrence written the other way. Depth is bounded by 101 here; on a longer list this is a
// stack-overflow waiting to happen, which is why the iterative version is primary.
class SolutionRecursive {
    ListNode* add(ListNode* a, ListNode* b, int carry) {
        if (!a && !b && !carry) return nullptr;
        int sum = carry + (a ? a->val : 0) + (b ? b->val : 0);
        ListNode* node = new ListNode(sum % 10);
        node->next = add(a ? a->next : nullptr, b ? b->next : nullptr, sum / 10);
        return node;
    }

public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) { return add(l1, l2, 0); }
};

#ifndef LEETCODE_SUBMIT
static ListNode* build(const vector<int>& v) {
    ListNode dummy;
    ListNode* t = &dummy;
    for (int x : v) { t->next = new ListNode(x); t = t->next; }
    return dummy.next;
}
static vector<int> dump(ListNode* n) {
    vector<int> v;
    for (; n; n = n->next) v.push_back(n->val);
    return v;
}
static void freeList(ListNode* n) { while (n) { ListNode* nx = n->next; delete n; n = nx; } }

static void check(vector<int> a, vector<int> b, vector<int> want) {
    for (int which = 0; which < 2; ++which) {
        ListNode *la = build(a), *lb = build(b);
        ListNode* got = which == 0 ? Solution().addTwoNumbers(la, lb)
                                   : SolutionRecursive().addTwoNumbers(la, lb);
        assert(dump(got) == want);
        freeList(la); freeList(lb); freeList(got);
    }
}
int main() {
    check({2, 4, 3}, {5, 6, 4}, {7, 0, 8});          // sample 1: 342 + 465 = 807
    check({0}, {0}, {0});                            // sample 2
    check({9, 9, 9, 9, 9, 9, 9}, {9, 9, 9, 9}, {8, 9, 9, 9, 0, 0, 0, 1});   // sample 3
    check({5}, {5}, {0, 1});                         // the carry needs a node past both lists
    check({0}, {7, 3}, {7, 3});                      // zero plus a number
    check({1}, {9, 9, 9}, {0, 0, 0, 1});             // a single digit ripples a carry the whole way
    check({9, 9}, {1}, {0, 0, 1});
    check({1, 8}, {0}, {1, 8});                      // unequal lengths, no carry
    check({2, 4, 9}, {5, 6, 4, 9}, {7, 0, 4, 0, 1}); // unequal lengths WITH a trailing carry
    {   // 100 nodes each, the stated limit: all nines plus 1 becomes 101 digits.
        // 100 digits is far past any 64-bit integer, so converting to a number and back cannot work.
        vector<int> nines(100, 9), one(1, 1), want(100, 0);
        want.push_back(1);
        check(nines, one, want);
        vector<int> zeros(100, 0);
        zeros[99] = 1;                               // no leading zeros: the top digit is nonzero
        check(nines, zeros, [] {
            vector<int> w(100, 9);
            w[99] = 0;                               // 9 + 1 at the top carries out
            w.push_back(1);
            return w;
        }());
    }
    puts("add-two-numbers: ok");
}
#endif
