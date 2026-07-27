// delete-node-in-a-linked-list | LC 237 | Medium | https://leetcode.com/problems/delete-node-in-a-linked-list/
// Approaches: 1) copy the successor's value over the node, then unlink the successor, O(1)  <- primary
//             2) shift every later value one step left and drop the tail, O(n), same trick unrolled
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(NULL) {}
};

// ===== Approach 1: become your successor. Time O(1), Space O(1). PRIMARY.
// You are handed a pointer into the middle of a list and never the head, so the predecessor is
// unreachable: there is no way to make anything point past this node. Deleting a node object is
// therefore impossible. What the problem actually asks for is weaker, and the statement spells it out
// in terms of the list's CONTENTS: node's value must no longer appear, the length must drop by one,
// and the order on both sides must survive. That is satisfiable without touching the predecessor.
// Overwrite this node's value with the successor's, then splice the successor out. The node object
// stays where it is and takes over the successor's identity; the deleted object is the successor.
//
// "node is not the last node" is exactly what makes this legal, and it is load-bearing twice over.
// Mechanically, node->next is dereferenced, so a tail would be a null dereference. Structurally, the
// trick works by shifting the identity of the deletion one step forward, and at the tail there is
// nowhere forward to shift it to. Removing a tail means writing nullptr into the predecessor's next
// field, and the predecessor is unreachable from node alone. Setting node->next = nullptr on a tail
// changes nothing: the predecessor still points at the node, whose value is still in the list. So the
// guarantee is not a convenience, it marks the boundary of what the O(1) view can solve at all.
//
// The successor object is deliberately not freed here, matching what the judge expects: it owns the
// list's memory and "delete" in this problem means "remove from the list", not "free". The tests below
// track every allocation separately and free them all at the end.
class Solution {
public:
    void deleteNode(ListNode* node) {
        node->val = node->next->val;
        node->next = node->next->next;
    }
};

// ===== Approach 2: shift the whole suffix left, then drop the tail. Time O(n), Space O(1).
// The same idea applied repeatedly instead of once. Every value from node onward slides one position
// toward the head, which leaves the last node holding a duplicate, and that one CAN be unlinked
// because the walk kept its predecessor. Strictly worse (O(n) versus O(1), and it touches n nodes to
// achieve the same list), but it makes the point that approach 1 is not a hack around the rules: the
// two produce identical lists, and this version never lies about which object is being removed. It
// needs the same non-tail guarantee, since on a tail the loop body never runs and prev->next = nullptr
// would sever the node itself while leaving the predecessor pointing at it.
class SolutionShift {
public:
    void deleteNode(ListNode* node) {
        ListNode* prev = node;
        while (node->next) {
            node->val = node->next->val;
            prev = node;
            node = node->next;
        }
        prev->next = nullptr;
    }
};

#ifndef LEETCODE_SUBMIT
static vector<ListNode*> g_alloc;                        // every node ever built, freed at the end

static ListNode* build(const vector<int>& vals) {
    ListNode dummy(0);
    ListNode* cur = &dummy;
    for (int v : vals) {
        cur->next = new ListNode(v);
        g_alloc.push_back(cur->next);
        cur = cur->next;
    }
    return dummy.next;
}

static ListNode* findVal(ListNode* head, int v) {        // values are unique per the constraints
    while (head && head->val != v) head = head->next;
    return head;
}

static vector<int> dump(ListNode* head) {
    vector<int> out;
    for (; head; head = head->next) out.push_back(head->val);
    return out;
}

int main() {
    {   // sample 1: delete the node holding 5
        ListNode* head = build({4, 5, 1, 9});
        Solution().deleteNode(findVal(head, 5));
        assert((dump(head) == vector<int>{4, 1, 9}));
    }
    {   // sample 2: delete the node holding 1
        ListNode* head = build({4, 5, 1, 9});
        Solution().deleteNode(findVal(head, 1));
        assert((dump(head) == vector<int>{4, 5, 9}));
    }
    for (ListNode* p : g_alloc) delete p;
    puts("delete-node-in-a-linked-list: ok");
}
#endif
