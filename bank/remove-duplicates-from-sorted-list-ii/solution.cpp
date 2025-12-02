// remove-duplicates-from-sorted-list-ii | LC 82 | Medium | https://leetcode.com/problems/remove-duplicates-from-sorted-list-ii/
// Approaches: 1) dummy head + prev pointer, skip whole runs  <- primary  2) recursion on the tail
// C++ only: pointer surgery is the lesson and it reads the same in every language.
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

// ===== Approach 1: dummy head, prev lags behind the run. Time O(n), Space O(1). PRIMARY.
// This is LC 83's harder twin: 83 keeps one copy of a duplicate, 82 deletes every copy. That is
// why prev cannot be `cur` from the previous iteration, the node you are standing on may itself be
// about to vanish. The dummy exists because the head is deletable ([1,1,2] returns a new head), so
// without it every reassignment needs a "am I at the front" branch.
// prev only advances when cur survives; when a run is found, cur is walked to the first node past
// the run and prev->next is spliced straight to it.
class Solution {
public:
    ListNode* deleteDuplicates(ListNode* head) {
        ListNode dummy(0, head);
        ListNode *prev = &dummy, *cur = head;
        while (cur) {
            if (cur->next && cur->next->val == cur->val) {
                int v = cur->val;
                while (cur && cur->val == v) cur = cur->next;   // skip the ENTIRE run
                prev->next = cur;                               // prev stays put: cur is unverified
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
        return dummy.next;
    }
};

// ===== Approach 2: recursion. Time O(n), Space O(n) call stack.
// "The answer for this list is the answer for the tail, with the head glued back on if it is
// unique." No dummy node needed because returning a different head is the natural thing a
// recursive function does. n <= 300 here, so the stack depth is a non-issue; on a million-node
// list it would be.
class SolutionRecursive {
public:
    ListNode* deleteDuplicates(ListNode* head) {
        if (!head || !head->next) return head;
        if (head->val == head->next->val) {
            int v = head->val;
            while (head && head->val == v) head = head->next;
            return deleteDuplicates(head);             // whole run dropped, restart on what is left
        }
        head->next = deleteDuplicates(head->next);
        return head;
    }
};

#ifndef LEETCODE_SUBMIT
// Nodes live in a deque so references stay valid as it grows: no new/delete, no leak when the
// solution drops nodes out of the returned list.
struct Arena {
    deque<ListNode> nodes;
    ListNode* build(const vector<int>& v) {
        ListNode* head = nullptr;
        ListNode** tail = &head;
        for (int x : v) {
            nodes.emplace_back(x);
            *tail = &nodes.back();
            tail = &nodes.back().next;
        }
        return head;
    }
};
static vector<int> dump(ListNode* p) {
    vector<int> out;
    for (; p; p = p->next) out.push_back(p->val);
    return out;
}
static void check(vector<int> v, vector<int> want) {
    { Arena a; assert(dump(Solution().deleteDuplicates(a.build(v))) == want); }
    { Arena a; assert(dump(SolutionRecursive().deleteDuplicates(a.build(v))) == want); }
}
int main() {
    check({1, 2, 3, 3, 4, 4, 5}, {1, 2, 5});           // sample 1
    check({1, 1, 1, 2, 3}, {2, 3});                    // sample 2: the head itself is deleted
    check({}, {});                                     // empty list, the stated lower bound n = 0
    check({1}, {1});                                   // single node
    check({1, 1}, {});                                 // everything deleted, result is empty
    check({1, 1, 1, 1}, {});                           // one long run
    check({1, 2, 3}, {1, 2, 3});                       // no duplicates at all
    check({1, 2, 2}, {1});                             // run at the very end
    check({-100, -100, 0, 100, 100}, {0});             // value bounds, survivor in the middle
    check({1, 1, 2, 2, 3, 3}, {});                     // adjacent runs, nothing survives
    {                                                  // n at the stated limit of 300: 150 pairs
        vector<int> v;
        for (int i = 0; i < 150; ++i) { v.push_back(i); v.push_back(i); }
        check(v, {});
    }
    {                                                  // 300 nodes, only the last is unique
        vector<int> v(299, -100);
        v.push_back(100);
        check(v, {100});
    }
    puts("remove-duplicates-from-sorted-list-ii: ok");
}
#endif
