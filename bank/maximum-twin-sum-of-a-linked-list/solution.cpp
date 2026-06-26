// maximum-twin-sum-of-a-linked-list | LC 2130 | Medium | https://leetcode.com/problems/maximum-twin-sum-of-a-linked-list/
// Approaches: 1) find middle, reverse second half, walk both halves  <- primary  2) copy values into a vector  3) stack of the first half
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

// ===== Approach 1: slow/fast to the middle, reverse the back half, pair off. Time O(n), Space O(1). PRIMARY.
// n is guaranteed even, so the slow/fast walk with `while (fast && fast->next)` lands slow exactly on
// the first node of the second half, and the two halves come out the same length. Twin sums are
// bounded by 2e5, so int is fine.
// The list is left mutated (second half reversed). LeetCode does not care; if a caller did, reverse
// it back before returning.
class Solution {
public:
    int pairSum(ListNode* head) {
        ListNode *slow = head, *fast = head;
        while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }
        ListNode* second = nullptr;                 // reverse slow..end in place
        while (slow) { ListNode* nxt = slow->next; slow->next = second; second = slow; slow = nxt; }
        int best = 0;
        for (ListNode* a = head; second; a = a->next, second = second->next)
            best = max(best, a->val + second->val);
        return best;
    }
};

// ===== Approach 2: dump the values into a vector, then two indices. Time O(n), Space O(n).
// The obvious first answer, and the one to write if mutating the input is off the table.
class SolutionArray {
public:
    int pairSum(ListNode* head) {
        vector<int> v;
        for (ListNode* p = head; p; p = p->next) v.push_back(p->val);
        int best = 0;
        for (int i = 0, j = (int)v.size() - 1; i < j; ++i, --j) best = max(best, v[i] + v[j]);
        return best;
    }
};

// ===== Approach 3: push the first half on a stack, pop against the second half. Time O(n), Space O(n/2).
// Half the memory of approach 2 and no second traversal to build it; the stack is the reversal.
class SolutionStack {
public:
    int pairSum(ListNode* head) {
        ListNode *slow = head, *fast = head;
        vector<int> st;
        while (fast && fast->next) { st.push_back(slow->val); slow = slow->next; fast = fast->next->next; }
        int best = 0;
        for (ListNode* p = slow; p; p = p->next) { best = max(best, p->val + st.back()); st.pop_back(); }
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
// Nodes live in a deque so nothing is new'd and nothing leaks; a deque never relocates the elements
// already in it, so pointers taken from it stay valid as the list grows.
static deque<ListNode>& pool() { static deque<ListNode> p; return p; }
static ListNode* build(const vector<int>& v) {
    ListNode* head = nullptr;
    ListNode** tail = &head;
    for (int x : v) { pool().emplace_back(x); *tail = &pool().back(); tail = &(*tail)->next; }
    return head;
}

static void checkAll(const vector<int>& v, int want) {
    // Approach 1 rewires the list, so every solution gets its own copy.
    assert(Solution().pairSum(build(v)) == want);
    assert(SolutionArray().pairSum(build(v)) == want);
    assert(SolutionStack().pairSum(build(v)) == want);
}

int main() {
    checkAll({5, 4, 2, 1}, 6);                  // sample 1, every twin sum is 6
    checkAll({4, 2, 2, 3}, 7);                  // sample 2, max is the outer pair
    checkAll({1, 100000}, 100001);              // sample 3, n = 2 and the value ceiling
    checkAll({1, 1}, 2);                        // smallest list, both values at the floor
    checkAll({1, 2, 3, 4, 5, 6}, 7);            // sorted: all twin sums equal, no single pair dominates
    // "the answer is just head + tail" passes all three samples (sample 1 has every twin sum equal,
    // sample 2's outer pair is the max, sample 3 has one pair). This is the case that kills it.
    checkAll({1, 1, 1, 100000, 1, 1}, 100001);  // the winner is an inner pair, not the outer one
    checkAll({100000, 1, 1, 1, 1, 100000}, 200000);  // the winner is the outer pair; max possible sum

    // n at the stated limit (1e5) with the peak planted in the middle. Anything quadratic dies here.
    {
        vector<int> big(100000, 1);
        big[49999] = 100000;
        big[50000] = 99999;                     // these two are twins of each other
        checkAll(big, 199999);
    }
    puts("maximum-twin-sum-of-a-linked-list: ok");
}
#endif
