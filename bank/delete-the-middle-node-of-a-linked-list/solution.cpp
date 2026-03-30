// delete-the-middle-node-of-a-linked-list | LC 2095 | Medium |
// https://leetcode.com/problems/delete-the-middle-node-of-a-linked-list/
// Approaches: 1) slow/fast pointers with a trailing prev, one pass, O(1) space  <- primary
//             2) count the length, then walk to index n/2 - 1, two passes
//             3) the "first middle" pointer setup, kept as the counterexample
//
// The node to delete is index floor(n/2) 0-based: 0, 1, 1, 2, 2 for n = 1..5. That is the SECOND
// middle for even n, so the pointer setup matters. Starting slow and fast both at head and advancing
// while (fast && fast->next) leaves slow exactly on index floor(n/2), and prev one behind it.
//
// n == 1 is the case the three official examples never show and the one that segfaults a careless
// solution: the middle is the head itself, prev is still null after zero iterations, and the answer is
// an empty list. Handle it before touching prev->next.
//
// The classic wrong setup is fast = head->next, which lands slow on the FIRST middle, index
// floor((n-1)/2). Sample 2 (n = 4, delete index 2) already exposes that, so no separating input has to
// be invented; SolutionFirstMiddleWRONG below pins the difference on that sample.
//
// Up to 10^5 nodes, so nothing recursive.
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

// ===== Approach 1: slow/fast with prev. Time O(n), Space O(1). PRIMARY.
class Solution {
public:
    ListNode* deleteMiddle(ListNode* head) {
        if (!head->next) { delete head; return nullptr; }  // n == 1: the list becomes empty
        ListNode *prev = nullptr, *slow = head, *fast = head;
        while (fast && fast->next) {
            prev = slow;
            slow = slow->next;
            fast = fast->next->next;
        }
        prev->next = slow->next;
        delete slow;
        return head;
    }
};

// ===== Approach 2: measure first, then cut. Time O(n) over two passes, Space O(1).
// The obvious version, and the one to write when the index rule is anything more complicated than a
// half: the pointer trick only encodes floor(n/2).
class SolutionCount {
public:
    ListNode* deleteMiddle(ListNode* head) {
        int n = 0;
        for (ListNode* p = head; p; p = p->next) ++n;
        if (n == 1) { delete head; return nullptr; }
        ListNode* prev = head;
        for (int i = 0; i < n / 2 - 1; ++i) prev = prev->next;
        ListNode* mid = prev->next;
        prev->next = mid->next;
        delete mid;
        return head;
    }
};

// ===== Approach 3: the WRONG pointer setup. Kept only as the counterexample.
// fast starting one ahead stops the walk one step early on even n, so it deletes index
// floor((n-1)/2), the first middle, instead of floor(n/2).
class SolutionFirstMiddleWRONG {
public:
    ListNode* deleteMiddle(ListNode* head) {
        if (!head->next) { delete head; return nullptr; }
        ListNode *prev = nullptr, *slow = head, *fast = head->next;
        while (fast && fast->next) {
            prev = slow;
            slow = slow->next;
            fast = fast->next->next;
        }
        if (!prev) {  // n == 2 lands on index 0, i.e. the head
            ListNode* nh = head->next;
            delete head;
            return nh;
        }
        prev->next = slow->next;
        delete slow;
        return head;
    }
};

#ifndef LEETCODE_SUBMIT
namespace {
ListNode* build(const vector<int>& v) {
    ListNode dummy;
    ListNode* tail = &dummy;
    for (int x : v) tail = tail->next = new ListNode(x);
    return dummy.next;
}
vector<int> dump(ListNode* h) {
    vector<int> v;
    for (; h; h = h->next) v.push_back(h->val);
    return v;
}
void freeList(ListNode* h) {
    while (h) { ListNode* n = h->next; delete h; h = n; }
}

void check(vector<int> in, vector<int> want) {
    for (int which = 0; which < 2; ++which) {
        ListNode* h = build(in);
        ListNode* got = which == 0 ? Solution().deleteMiddle(h) : SolutionCount().deleteMiddle(h);
        assert(dump(got) == want);
        freeList(got);
    }
}
vector<int> wrongOn(vector<int> in) {
    ListNode* got = SolutionFirstMiddleWRONG().deleteMiddle(build(in));
    vector<int> v = dump(got);
    freeList(got);
    return v;
}
}  // namespace

int main() {
    check({1, 3, 4, 7, 1, 2, 6}, {1, 3, 4, 1, 2, 6});  // sample 1: n = 7, drop index 3
    check({1, 2, 3, 4}, {1, 2, 4});                    // sample 2: n = 4, drop index 2
    check({2, 1}, {2});                                // sample 3: n = 2, drop index 1

    // the wrong pointer setup: right on the odd-length sample, wrong on the two even ones, so the
    // official examples already separate it.
    assert((wrongOn({1, 3, 4, 7, 1, 2, 6}) == vector<int>{1, 3, 4, 1, 2, 6}));
    assert((wrongOn({1, 2, 3, 4}) == vector<int>{1, 3, 4}));  // truth is {1, 2, 4}
    assert((wrongOn({2, 1}) == vector<int>{1}));              // truth is {2}

    check({5}, {});           // n == 1, not covered by any sample: the list becomes empty
    check({1, 2, 3}, {1, 3}); // n == 3, drop index 1
    check({1, 2, 3, 4, 5}, {1, 2, 4, 5});  // n == 5, drop index 2
    check({7, 7, 7, 7}, {7, 7, 7});        // all equal: position, not value, decides
    check({1, 100000}, {1});               // value bound

    // the index rule itself, checked for every length up to 40
    for (int n = 1; n <= 40; ++n) {
        vector<int> in(n), want;
        iota(in.begin(), in.end(), 0);
        for (int i = 0; i < n; ++i)
            if (i != n / 2) want.push_back(i);
        check(in, want);
    }

    // n at the stated limit: one pass, no recursion
    {
        int n = 100000;
        vector<int> in(n);
        iota(in.begin(), in.end(), 1);
        ListNode* got = Solution().deleteMiddle(build(in));
        vector<int> out = dump(got);
        assert((int)out.size() == n - 1);
        assert(out[n / 2 - 1] == n / 2);        // the node before the hole
        assert(out[n / 2] == n / 2 + 2);        // the value that followed the deleted one
        freeList(got);
    }

    puts("delete-the-middle-node-of-a-linked-list: ok");
}
#endif
