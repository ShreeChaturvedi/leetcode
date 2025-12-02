// reverse-linked-list-ii | LC 92 | Medium | https://leetcode.com/problems/reverse-linked-list-ii/
// Approaches: 1) dummy head + head insertion, one pass  <- primary  2) split, reverse, re-splice
// Constraints: 1 <= n <= 500, 1 <= left <= right <= n. Positions are 1-indexed and inclusive.
// The dummy head exists for exactly one case: left == 1, where the list's head changes.
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

// ===== Approach 1: head insertion in place. Time O(n), Space O(1). PRIMARY.
// Walk prev to the node before position left. Then repeatedly unhook the node AFTER cur and
// splice it directly after prev. cur never moves; it drifts backwards through the sublist and
// ends up as its tail, already pointing at whatever follows position right. right - left moves.
class Solution {
public:
    ListNode* reverseBetween(ListNode* head, int left, int right) {
        if (!head || left == right) return head;
        ListNode dummy(0, head);
        ListNode* prev = &dummy;
        for (int i = 1; i < left; ++i) prev = prev->next;
        ListNode* cur = prev->next;                 // stays the sublist's last node throughout
        for (int i = 0; i < right - left; ++i) {
            ListNode* move = cur->next;             // pull the next node to the front
            cur->next = move->next;
            move->next = prev->next;
            prev->next = move;
        }
        return dummy.next;
    }
};

// ===== Approach 2: cut the sublist out, reverse it standalone, sew it back. Time O(n), Space O(1).
// Two passes and four pointers to keep straight, but it reuses plain reverse-a-list, which is why
// most people reach for it first. Kept as the contrast: same work, more bookkeeping.
class SolutionSplice {
public:
    ListNode* reverseBetween(ListNode* head, int left, int right) {
        ListNode dummy(0, head);
        ListNode* beforeLeft = &dummy;
        for (int i = 1; i < left; ++i) beforeLeft = beforeLeft->next;
        ListNode* subTail = beforeLeft->next;       // node at position left, the tail after reversal
        ListNode* prev = nullptr;
        ListNode* cur = subTail;
        for (int i = 0; i <= right - left; ++i) {   // inclusive, so right - left + 1 nodes
            ListNode* nxt = cur->next;
            cur->next = prev;
            prev = cur;
            cur = nxt;
        }
        beforeLeft->next = prev;                    // prev is the node from position right
        subTail->next = cur;                        // cur is the node after position right (or null)
        return dummy.next;
    }
};

#ifndef LEETCODE_SUBMIT
static ListNode* build(const vector<int>& v) {
    ListNode dummy;
    ListNode* tail = &dummy;
    for (int x : v) { tail->next = new ListNode(x); tail = tail->next; }
    return dummy.next;
}
static vector<int> dump(ListNode* head) {           // guard: a botched splice makes a cycle
    vector<int> out;
    for (int guard = 0; head; head = head->next) {
        out.push_back(head->val);
        assert(++guard <= 100000 && "cycle in the result list");
    }
    return out;
}
static void freeList(ListNode* head) {
    while (head) { ListNode* nxt = head->next; delete head; head = nxt; }
}
static void check(vector<int> in, int left, int right, vector<int> want) {
    ListNode* a = Solution().reverseBetween(build(in), left, right);
    assert(dump(a) == want);
    freeList(a);
    ListNode* b = SolutionSplice().reverseBetween(build(in), left, right);
    assert(dump(b) == want);
    freeList(b);
}
int main() {
    check({1, 2, 3, 4, 5}, 2, 4, {1, 4, 3, 2, 5});      // sample 1
    check({5}, 1, 1, {5});                              // sample 2: n = 1, no-op
    check({1, 2, 3, 4, 5}, 1, 5, {5, 4, 3, 2, 1});      // whole list, head changes
    check({1, 2, 3, 4, 5}, 1, 2, {2, 1, 3, 4, 5});      // left == 1, the reason for the dummy
    check({1, 2, 3, 4, 5}, 4, 5, {1, 2, 3, 5, 4});      // sublist ends at the tail
    check({1, 2, 3, 4, 5}, 3, 3, {1, 2, 3, 4, 5});      // left == right, no-op mid-list
    check({1, 2}, 1, 2, {2, 1});                        // two nodes
    check({7, 7, 7, 7}, 2, 3, {7, 7, 7, 7});            // duplicate values
    check({-500, 0, 500}, 1, 3, {500, 0, -500});        // negative values
    {                                                   // n at the stated limit of 500, full reverse
        int n = 500;
        vector<int> in(n);
        iota(in.begin(), in.end(), 1);
        vector<int> want(in.rbegin(), in.rend());
        check(in, 1, n, want);
    }
    {                                                   // n = 500, interior window [100, 400]
        int n = 500;
        vector<int> in(n);
        iota(in.begin(), in.end(), 1);
        vector<int> want = in;
        reverse(want.begin() + 99, want.begin() + 400);
        check(in, 100, 400, want);
    }
    puts("reverse-linked-list-ii: ok");
}
#endif
