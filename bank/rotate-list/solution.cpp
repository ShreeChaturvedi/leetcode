// rotate-list | LC 61 | Medium | https://leetcode.com/problems/rotate-list/
// Approaches: 1) close the list into a ring, walk to the new tail, cut  <- primary
//             2) two pointers a gap of k % n apart, no ring
// Two traps: k goes to 2 * 10^9 so it MUST be reduced mod n before anything else, and the list can
// be empty. Rotating right by k means the last k % n nodes move to the front, so the new head is at
// index n - k % n.
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

// ===== Approach 1: ring and cut. Time O(n), Space O(1). PRIMARY.
// One pass measures n and lands on the old tail. Join tail->head to make a cycle, then step
// n - k % n - 1 nodes from the head to reach the new tail and break there. Counting the steps from
// the head rather than the tail is what keeps the arithmetic off by nothing.
class Solution {
public:
    ListNode* rotateRight(ListNode* head, int k) {
        if (!head || !head->next) return head;
        int n = 1;
        ListNode* tail = head;
        while (tail->next) { tail = tail->next; ++n; }
        k %= n;                                     // 2*10^9 % n, must happen before any walking
        if (k == 0) return head;
        tail->next = head;                          // close the ring
        ListNode* newTail = head;
        for (int i = 0; i < n - k - 1; ++i) newTail = newTail->next;
        ListNode* newHead = newTail->next;
        newTail->next = nullptr;                    // reopen it
        return newHead;
    }
};

// ===== Approach 2: gap pointers. Time O(n) but two passes, Space O(1).
// Still needs the length first (k % n is unavoidable), then advances `fast` k steps ahead of `slow`
// and slides both until fast is the tail. slow is then the new tail. No cycle ever exists, which is
// the reason to prefer this when a bug in the ring version would hang the judge.
class SolutionGap {
public:
    ListNode* rotateRight(ListNode* head, int k) {
        if (!head || !head->next) return head;
        int n = 0;
        for (ListNode* p = head; p; p = p->next) ++n;
        k %= n;
        if (k == 0) return head;
        ListNode* fast = head;
        for (int i = 0; i < k; ++i) fast = fast->next;
        ListNode* slow = head;
        while (fast->next) { fast = fast->next; slow = slow->next; }
        ListNode* newHead = slow->next;
        slow->next = nullptr;
        fast->next = head;
        return newHead;
    }
};

#ifndef LEETCODE_SUBMIT
static ListNode* build(const vector<int>& v) {
    ListNode dummy, *cur = &dummy;
    for (int x : v) cur = cur->next = new ListNode(x);
    return dummy.next;
}
static vector<int> dump(ListNode* h) {
    vector<int> out;
    for (int guard = 0; h; h = h->next)
        if (++guard > 10000) { out.push_back(-999999); break; }   // catches a left-behind cycle
        else out.push_back(h->val);
    return out;
}
static void check(vector<int> in, int k, vector<int> want) {
    assert(dump(Solution().rotateRight(build(in), k)) == want);
    assert(dump(SolutionGap().rotateRight(build(in), k)) == want);
}
int main() {
    check({1, 2, 3, 4, 5}, 2, {4, 5, 1, 2, 3});        // sample 1
    check({0, 1, 2}, 4, {2, 0, 1});                    // sample 2, k > n
    check({}, 3, {});                                  // empty list
    check({7}, 0, {7});                                // single node, k == 0
    check({7}, 1000000000, {7});                       // single node, huge k
    check({1, 2}, 2, {1, 2});                          // k a multiple of n, identity
    check({1, 2, 3, 4, 5}, 5, {1, 2, 3, 4, 5});        // full turn
    check({1, 2, 3, 4, 5}, 0, {1, 2, 3, 4, 5});        // no rotation
    check({-100, 100}, 1, {100, -100});                // value bounds
    check({1, 2, 3}, 2000000000, {2, 3, 1});           // k at the stated maximum: 2e9 % 3 == 2
    {                                                  // n at the stated limit, k not a multiple
        int n = 500, k = 123;
        vector<int> a(n), want(n);
        for (int i = 0; i < n; ++i) a[i] = i % 201 - 100;
        for (int i = 0; i < n; ++i) want[i] = a[(i + n - k) % n];
        check(a, k, want);
        check(a, k + 4 * n, want);                     // same answer after extra full turns
    }
    puts("rotate-list: ok");
}
#endif
