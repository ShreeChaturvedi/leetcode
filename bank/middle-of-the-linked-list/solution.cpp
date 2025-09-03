// middle-of-the-linked-list | LC 876 | Easy | https://leetcode.com/problems/middle-of-the-linked-list/
// Approaches: 1) count the nodes, walk n/2 again (two passes)  2) slow/fast pointers, one pass  <- primary
// C++ only: pointer chasing is identical everywhere.
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

// ===== Approach 2: slow and fast pointers. Time O(n), Space O(1), one pass. PRIMARY.
// fast moves 2 steps per 1 of slow, so slow lands at floor(n/2). The loop condition is the whole
// problem: `fast && fast->next` stops with slow on the SECOND middle for even n, which is what the
// statement asks for. Using `fast->next && fast->next->next` would give the first middle instead.
class Solution {
public:
    ListNode* middleNode(ListNode* head) {
        ListNode *slow = head, *fast = head;
        while (fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
        }
        return slow;
    }
};

// ===== Approach 1: count then walk. Time O(n) but two passes, Space O(1).
// Fine here, but it needs the list to be traversable twice; the one-pass version does not.
class SolutionCount {
public:
    ListNode* middleNode(ListNode* head) {
        int n = 0;
        for (ListNode* p = head; p; p = p->next) ++n;
        ListNode* p = head;
        for (int i = 0; i < n / 2; ++i) p = p->next;
        return p;
    }
};

#ifndef LEETCODE_SUBMIT
static ListNode* build(const vector<int>& v) {
    ListNode dummy, *t = &dummy;
    for (int x : v) t = t->next = new ListNode(x);
    return dummy.next;
}
static vector<int> tail(ListNode* p) {
    vector<int> out;
    for (; p; p = p->next) out.push_back(p->val);
    return out;
}
static void freeList(ListNode* p) { while (p) { ListNode* n = p->next; delete p; p = n; } }
static void check(vector<int> v, vector<int> want) {
    for (auto fn : {+[](ListNode* h) { return Solution().middleNode(h); },
                    +[](ListNode* h) { return SolutionCount().middleNode(h); }}) {
        ListNode* head = build(v);
        assert(tail(fn(head)) == want);
        freeList(head);
    }
}
int main() {
    check({1, 2, 3, 4, 5}, {3, 4, 5});                 // sample 1: odd length
    check({1, 2, 3, 4, 5, 6}, {4, 5, 6});              // sample 2: even, the SECOND middle
    check({1}, {1});                                   // single node
    check({1, 2}, {2});                                // two nodes: the second one
    check({7, 7, 7, 7}, {7, 7});                       // duplicates, position is what matters
    {                                                  // n at the stated limit of 100 (even)
        vector<int> v(100);
        iota(v.begin(), v.end(), 1);
        check(v, vector<int>(v.begin() + 50, v.end()));
    }
    {                                                  // 99 nodes (odd): middle is index 49
        vector<int> v(99);
        iota(v.begin(), v.end(), 1);
        check(v, vector<int>(v.begin() + 49, v.end()));
    }
    puts("middle-of-the-linked-list: ok");
}
#endif
