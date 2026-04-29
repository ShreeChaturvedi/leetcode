// insertion-sort-list | LC 147 | Medium | https://leetcode.com/problems/insertion-sort-list/
// Approaches: 1) dummy head + rescan from the front, with a tail shortcut, O(n^2) worst / O(n) sorted
//                <- primary
//             2) the same without the shortcut, the plain textbook version
//             3) the version that never rewinds the scan pointer, kept as the counterexample
//
// The list is singly linked, so there is no walking backwards to find the insertion point. Every
// insertion has to scan forward from a known-good starting point, and the only such point in general
// is the dummy head. That is what makes this O(n^2): n <= 5000, so ~1.2 * 10^7 pointer comparisons
// worst case, which passes.
//
// Three things to get right:
//   - Save `next` BEFORE relinking. The moment you set cur->next you have lost the rest of the input.
//   - Sort a list you are cutting apart, not one you are traversing: the sorted part hangs off a
//     local dummy node, the unsorted part is still reachable through the saved `next`.
//   - REWIND. `prev` must restart at the dummy for each new element. Carrying `prev` over from the
//     previous insertion is the classic bug and it survives sample 1 ([4,2,1,3] happens never to
//     advance prev into a bad spot) but not sample 2, [-1,5,3,4,0], where it produces
//     [-1,3,0,4,5]. So no separating input has to be invented; SolutionNoRewindWRONG is pinned on
//     sample 2.
// The tail shortcut is the one cheap win: if the new element is >= the last element of the sorted
// part, it belongs at the end, so skip the scan entirely. That turns an already-sorted input from
// O(n^2) into O(n) and costs one comparison otherwise.
//
// Values are -5000..5000 and the list has at least 1 node, so no empty-input case on the judge; the
// guard is one line and the tests cover it anyway.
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

// ===== Approach 1: insertion sort with a dummy head and a tail shortcut. Time O(n^2), Space O(1). PRIMARY.
// `tail` is the last node of the sorted part. It only changes when the inserted node lands at the end,
// which is exactly the case `cur->next == nullptr` after relinking.
class Solution {
public:
    ListNode* insertionSortList(ListNode* head) {
        ListNode dummy(0);
        ListNode* tail = nullptr;
        ListNode* cur = head;
        while (cur) {
            ListNode* next = cur->next;                       // save before relinking
            ListNode* prev = &dummy;                          // rewind, every time
            if (tail && tail->val <= cur->val) prev = tail;    // shortcut: goes straight to the end
            while (prev->next && prev->next->val <= cur->val) prev = prev->next;
            cur->next = prev->next;
            prev->next = cur;
            if (!cur->next) tail = cur;
            cur = next;
        }
        return dummy.next;
    }
};

// ===== Approach 2: textbook insertion sort, no shortcut. Time O(n^2), Space O(1).
// Every element rescans the sorted prefix from the dummy, so an already-sorted list is the worst case
// rather than the best one. Kept because it is the version the shortcut is an optimization of.
class SolutionPlain {
public:
    ListNode* insertionSortList(ListNode* head) {
        ListNode dummy(0);
        ListNode* cur = head;
        while (cur) {
            ListNode* next = cur->next;
            ListNode* prev = &dummy;
            while (prev->next && prev->next->val <= cur->val) prev = prev->next;
            cur->next = prev->next;
            prev->next = cur;
            cur = next;
        }
        return dummy.next;
    }
};

// ===== WRONG: `prev` is hoisted out of the loop and never rewound. Run against sample 2.
// It only misbehaves once prev has advanced past a position a later, smaller element needs.
class SolutionNoRewindWRONG {
public:
    ListNode* insertionSortList(ListNode* head) {
        ListNode dummy(0);
        ListNode* prev = &dummy;
        ListNode* cur = head;
        while (cur) {
            ListNode* next = cur->next;
            while (prev->next && prev->next->val <= cur->val) prev = prev->next;
            cur->next = prev->next;
            prev->next = cur;
            cur = next;
        }
        return dummy.next;
    }
};

#ifndef LEETCODE_SUBMIT
static ListNode* build(const vector<int>& v) {
    ListNode dummy(0);
    ListNode* t = &dummy;
    for (int x : v) t = t->next = new ListNode(x);
    return dummy.next;
}
static vector<int> toVec(ListNode* h) {
    vector<int> out;
    for (int guard = 0; h; h = h->next) {
        out.push_back(h->val);
        assert(++guard <= 200000);   // a relink bug shows up as a cycle, not as a wrong value
    }
    return out;
}
static void check(vector<int> in) {
    vector<int> want = in;
    sort(want.begin(), want.end());
    assert(toVec(Solution().insertionSortList(build(in))) == want);
    assert(toVec(SolutionPlain().insertionSortList(build(in))) == want);
}
int main() {
    check({4, 2, 1, 3});         // sample 1
    check({-1, 5, 3, 4, 0});     // sample 2

    // Not rewinding `prev`. Sample 1 does not separate it, sample 2 does.
    assert((toVec(SolutionNoRewindWRONG().insertionSortList(build({4, 2, 1, 3}))) ==
            vector<int>{1, 2, 3, 4}));
    assert((toVec(SolutionNoRewindWRONG().insertionSortList(build({-1, 5, 3, 4, 0}))) ==
            vector<int>{-1, 3, 0, 4, 5}));

    check({1});                            // single node, the stated minimum
    check({2, 1});                         // two nodes, one swap
    check({1, 2, 3, 4, 5});                // already sorted: the shortcut path, zero rescans
    check({5, 4, 3, 2, 1});                // reverse sorted: every element inserts at the front
    check({3, 3, 3, 3});                   // all equal, `<=` keeps the scan moving past ties
    check({0, -5000, 5000, 0, -5000});     // duplicates plus both value bounds
    check({-5000, 5000});                  // value range endpoints only

    {   // n at the stated limit, random values in range
        mt19937 rng(147);
        vector<int> a(5000);
        for (int& x : a) x = (int)(rng() % 10001) - 5000;
        check(a);
    }
    {   // n at the limit, already sorted: the case the tail shortcut turns into a single pass
        vector<int> a(5000);
        for (int i = 0; i < 5000; ++i) a[i] = i - 2500;
        check(a);
    }
    {   // n at the limit, reverse sorted: the genuine O(n^2) worst case for both versions
        vector<int> a(5000);
        for (int i = 0; i < 5000; ++i) a[i] = 2500 - i;
        check(a);
    }
    {   // randomized small lists, including the empty list the judge never sends
        mt19937 rng(1470);
        for (int t = 0; t < 400; ++t) {
            int n = rng() % 12;
            vector<int> a(n);
            for (int& x : a) x = (int)(rng() % 9) - 4;
            check(a);
        }
    }
    puts("insertion-sort-list: ok");
}
#endif
