// remove-duplicates-from-sorted-list | LC 83 | Easy | https://leetcode.com/problems/remove-duplicates-from-sorted-list/
// Approaches: 1) one pass, splice out the runs  <- primary  2) recursive
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

// ===== Approach 1: single pass over the list, skipping equal successors. Time O(n), Space O(1).
// PRIMARY.
//
// The list is sorted, so every group of equal values is one contiguous run: comparing each node
// only to its immediate successor is enough, no set and no lookahead past one node.
//
// Two things to get right. First, advance `cur` only when you did NOT delete, otherwise you skip
// past the second element of a run of three and leave a duplicate ([1,1,1] -> [1,1]). Second,
// this is 83, not 82: the first occurrence of a duplicated value is KEPT. Removing whole runs is
// remove-duplicates-from-sorted-list-ii and needs a dummy head because the real head can vanish.
// Here head never changes, so no dummy is needed, and a null head just falls straight out.
//
// The `delete` is what LeetCode's own memory checker wants; note the order, read dup->next into
// cur->next before freeing, never after.
class Solution {
public:
    ListNode* deleteDuplicates(ListNode* head) {
        for (ListNode* cur = head; cur && cur->next; ) {
            if (cur->next->val == cur->val) {
                ListNode* dup = cur->next;
                cur->next = dup->next;    // read through dup before it is freed
                delete dup;
            } else {
                cur = cur->next;          // only advance when nothing was removed
            }
        }
        return head;
    }
};

// ===== Approach 2: recursive. Time O(n), Space O(n) for the call stack. Kept because it is the
// shortest correct statement of the rule ("the answer for this list is this node in front of the
// answer for the rest, collapsed if the head repeats"), and because the stack depth is the reason
// it is not the primary: n goes to 300 here so it is safe, but the same shape blows up on a list
// of 10^5.
class SolutionRecursive {
public:
    ListNode* deleteDuplicates(ListNode* head) {
        if (!head || !head->next) return head;
        head->next = deleteDuplicates(head->next);
        if (head->next && head->next->val == head->val) {
            ListNode* dup = head->next;
            head->next = dup->next;
            delete dup;
        }
        return head;
    }
};

#ifndef LEETCODE_SUBMIT
static ListNode* build(const vector<int>& v) {
    ListNode dummy;
    ListNode* t = &dummy;
    for (int x : v) t = t->next = new ListNode(x);
    return dummy.next;
}

static vector<int> dump(ListNode* h) {
    vector<int> v;
    for (; h; h = h->next) v.push_back(h->val);
    return v;
}

static void freeList(ListNode* h) {
    while (h) { ListNode* n = h->next; delete h; h = n; }
}

template <class S>
static void check(const vector<int>& in, const vector<int>& want) {
    ListNode* h = build(in);
    ListNode* out = S().deleteDuplicates(h);
    assert(dump(out) == want);
    freeList(out);
}

template <class S>
static void suite() {
    check<S>({1, 1, 2}, {1, 2});                    // example 1
    check<S>({1, 1, 2, 3, 3}, {1, 2, 3});           // example 2
    check<S>({}, {});                               // 0 nodes is legal: range is [0, 300]
    check<S>({7}, {7});                             // single node
    check<S>({4, 4}, {4});                          // whole list is one run
    check<S>({1, 1, 1, 1, 1}, {1});                 // long run: breaks the version that advances
                                                    // cur after a delete ([1,1,1] -> [1,1])
    check<S>({1, 2, 3, 4}, {1, 2, 3, 4});           // already distinct, nothing to do
    check<S>({-100, -100, 0, 100, 100}, {-100, 0, 100});   // the stated value bounds
    check<S>({1, 1, 2, 2, 3, 3, 4, 4}, {1, 2, 3, 4});      // alternating pairs
    check<S>({0, 0, 0, 1}, {0, 1});                 // run at the head, distinct tail
    check<S>({0, 1, 1, 1}, {0, 1});                 // distinct head, run at the tail
}

int main() {
    suite<Solution>();
    suite<SolutionRecursive>();

    {   // n at the stated limit, 300 nodes, every value repeated: 100 distinct values 0..99,
        // three copies each. Also confirms the recursive variant survives depth 300.
        vector<int> in, want;
        for (int v = 0; v < 100; ++v) {
            for (int k = 0; k < 3; ++k) in.push_back(v);
            want.push_back(v);
        }
        assert(in.size() == 300u);
        check<Solution>(in, want);
        check<SolutionRecursive>(in, want);
    }
    {   // 300 identical nodes, the maximum-length single run
        vector<int> in(300, -100);
        check<Solution>(in, {-100});
        check<SolutionRecursive>(in, {-100});
    }

    puts("remove-duplicates-from-sorted-list: ok");
}
#endif
