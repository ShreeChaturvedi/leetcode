// sort-list | LC 148 | Medium | https://leetcode.com/problems/sort-list/
// Approaches: 1) top-down merge sort O(log n) stack  2) bottom-up merge sort, O(1) space <- primary
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

// ===== Approach 2: bottom-up merge sort. Time O(n log n), Space O(1). PRIMARY.
// This is the one that answers the follow-up: no recursion, so no O(log n) stack.
// Pass `width` = 1, 2, 4, ... : walk the list cutting off two runs of `width` nodes, merge them,
// and splice the result onto a growing output tail. Quicksort is the wrong choice here (no random
// access, and a sorted list degenerates to O(n^2)); heap-based sorting needs O(n) extra.
// The two helpers do all the pointer work: `cut` detaches a prefix, `mergeInto` appends a merge
// to the tail and returns the new tail, so the next merge continues where this one stopped.
class Solution {
public:
    ListNode* sortList(ListNode* head) {
        int n = 0;
        for (ListNode* p = head; p; p = p->next) ++n;
        ListNode dummy(0, head);
        for (int width = 1; width < n; width *= 2) {
            ListNode* tail = &dummy;
            ListNode* cur = dummy.next;
            dummy.next = nullptr;                     // rebuilt from scratch each pass
            while (cur) {
                ListNode* left = cur;
                ListNode* right = cut(left, width);   // left is now exactly `width` nodes
                cur = cut(right, width);              // right likewise, cur is the remainder
                tail = mergeInto(left, right, tail);
            }
        }
        return dummy.next;
    }

private:
    // Keep the first n nodes of head, terminate them, and return the head of what follows.
    static ListNode* cut(ListNode* head, int n) {
        while (--n && head) head = head->next;
        if (!head) return nullptr;
        ListNode* rest = head->next;
        head->next = nullptr;
        return rest;
    }
    // Merge two sorted lists onto tail->next; return the last node of the merged run.
    static ListNode* mergeInto(ListNode* a, ListNode* b, ListNode* tail) {
        while (a && b) {
            if (a->val <= b->val) { tail->next = a; a = a->next; }
            else                  { tail->next = b; b = b->next; }
            tail = tail->next;
        }
        tail->next = a ? a : b;
        while (tail->next) tail = tail->next;
        return tail;
    }
};

// ===== Approach 1: top-down merge sort. Time O(n log n), Space O(log n) for the recursion.
// Easier to write and the usual interview answer. Split with slow/fast, but advance `fast` from
// head->next->next so a 2-node list splits 1/1: starting fast at head gives a 0/2 split and the
// recursion never terminates.
class SolutionTopDown {
public:
    ListNode* sortList(ListNode* head) {
        if (!head || !head->next) return head;
        ListNode *slow = head, *fast = head->next;
        while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }
        ListNode* mid = slow->next;
        slow->next = nullptr;
        return merge(sortList(head), sortList(mid));
    }

private:
    static ListNode* merge(ListNode* a, ListNode* b) {
        ListNode dummy(0);
        ListNode* tail = &dummy;
        while (a && b) {
            if (a->val <= b->val) { tail->next = a; a = a->next; }
            else                  { tail->next = b; b = b->next; }
            tail = tail->next;
        }
        tail->next = a ? a : b;
        return dummy.next;
    }
};

#ifndef LEETCODE_SUBMIT
static ListNode* build(const vector<int>& v) {
    ListNode dummy(0);
    ListNode* tail = &dummy;
    for (int x : v) { tail->next = new ListNode(x); tail = tail->next; }
    return dummy.next;
}
static vector<int> toVec(ListNode* head) {
    vector<int> v;
    for (ListNode* p = head; p; p = p->next) v.push_back(p->val);
    return v;
}
static void destroy(ListNode* head) {
    while (head) { ListNode* nx = head->next; delete head; head = nx; }
}
static void check(vector<int> v) {
    vector<int> want = v;
    sort(want.begin(), want.end());
    ListNode* a = Solution().sortList(build(v));
    assert(toVec(a) == want);
    destroy(a);
    ListNode* b = SolutionTopDown().sortList(build(v));
    assert(toVec(b) == want);
    destroy(b);
}
int main() {
    check({4, 2, 1, 3});                              // sample 1
    check({-1, 5, 3, 4, 0});                          // sample 2
    check({});                                        // sample 3: empty list
    check({1});                                       // single node
    check({2, 1});                                    // two nodes: the split that hangs a bad top-down
    check({1, 2, 3, 4, 5, 6, 7, 8});                  // already sorted
    check({8, 7, 6, 5, 4, 3, 2, 1});                  // reversed
    check({5, 5, 5, 5, 5});                           // all equal
    check({100000, -100000, 0, 100000, -100000});     // value bounds, with duplicates
    {                                                 // every length up to 33, random contents
        mt19937 rng(148);
        for (int n = 0; n <= 33; ++n)
            for (int t = 0; t < 8; ++t) {
                vector<int> v(n);
                for (int& x : v) x = (int)(rng() % 20) - 10;
                check(v);
            }
    }
    {                                                 // n at the stated limit: 5*10^4 nodes
        mt19937 rng(7);
        vector<int> v(50000);
        for (int& x : v) x = (int)(rng() % 200001) - 100000;
        vector<int> want = v;
        sort(want.begin(), want.end());
        ListNode* h = Solution().sortList(build(v));
        assert(toVec(h) == want);
        destroy(h);
    }
    puts("sort-list: ok");
}
#endif
