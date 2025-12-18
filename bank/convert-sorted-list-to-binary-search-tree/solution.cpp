// convert-sorted-list-to-binary-search-tree | LC 109 | Medium | https://leetcode.com/problems/convert-sorted-list-to-binary-search-tree/
// Approaches: 1) inorder simulation, build the tree by shape and consume the list left to right.
//                O(n) time, O(log n) stack, no copy of the list. <- primary
//             2) copy to a vector, recurse on index ranges. O(n) time, O(n) extra space. Simplest.
//             3) find the middle by slow/fast pointer and split. O(n log n), the obvious-but-slower one.
// The list is sorted, so its order IS the inorder traversal of any BST built from it. That kills the
// need to search for a middle element: decide the tree's shape from the count alone (left subtree of
// size n/2, then the root, then the right subtree), and let the recursion pull nodes off the list in
// exactly the order it needs them. Building left-first is what makes it work; the root's value is not
// known until its whole left subtree is built.
// The judge accepts any height-balanced answer, so the tests assert the two properties that define a
// correct answer, not one particular tree: inorder equals the input list, and every node's subtree
// heights differ by at most 1.
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode* l, TreeNode* r) : val(x), left(l), right(r) {}
};

// ===== Approach 1: inorder simulation. Time O(n), Space O(log n) recursion. PRIMARY.
class Solution {
    ListNode* cur = nullptr;
    TreeNode* build(int n) {
        if (n <= 0) return nullptr;
        TreeNode* left = build(n / 2);         // consumes the first n/2 list nodes
        TreeNode* root = new TreeNode(cur->val);
        cur = cur->next;                        // the (n/2)-th node is this root
        root->left = left;
        root->right = build(n - n / 2 - 1);
        return root;
    }
public:
    TreeNode* sortedListToBST(ListNode* head) {
        int n = 0;
        for (ListNode* p = head; p; p = p->next) ++n;
        cur = head;
        return build(n);
    }
};

// ===== Approach 2: copy to a vector, recurse on [lo, hi). Time O(n), Space O(n).
class SolutionArray {
    TreeNode* build(const vector<int>& a, int lo, int hi) {
        if (lo >= hi) return nullptr;
        int mid = lo + (hi - lo) / 2;
        TreeNode* root = new TreeNode(a[mid]);
        root->left = build(a, lo, mid);
        root->right = build(a, mid + 1, hi);
        return root;
    }
public:
    TreeNode* sortedListToBST(ListNode* head) {
        vector<int> a;
        for (ListNode* p = head; p; p = p->next) a.push_back(p->val);
        return build(a, 0, (int)a.size());
    }
};

// ===== Approach 3: slow/fast pointer to find and detach the middle. Time O(n log n), Space O(log n).
// Each level re-walks the whole segment to locate its middle, hence the extra log factor. It is the
// version most people write first; it passes, but approach 1 does the same work in one pass.
class SolutionSlowFast {
public:
    TreeNode* sortedListToBST(ListNode* head) {
        if (!head) return nullptr;
        if (!head->next) return new TreeNode(head->val);
        ListNode* prev = nullptr;
        ListNode* slow = head;
        ListNode* fast = head;
        while (fast && fast->next) {
            prev = slow;
            slow = slow->next;
            fast = fast->next->next;
        }
        prev->next = nullptr;                    // cut the left half loose; slow is the root
        TreeNode* root = new TreeNode(slow->val);
        root->left = sortedListToBST(head);
        root->right = sortedListToBST(slow->next);
        return root;
    }
};

#ifndef LEETCODE_SUBMIT
static ListNode* makeList(const vector<int>& a) {
    ListNode dummy;
    ListNode* t = &dummy;
    for (int v : a) { t->next = new ListNode(v); t = t->next; }
    return dummy.next;
}

static void inorder(TreeNode* r, vector<int>& out) {
    if (!r) return;
    inorder(r->left, out);
    out.push_back(r->val);
    inorder(r->right, out);
}

// Returns the height, or -1 if any node in the subtree is unbalanced.
static int balancedHeight(TreeNode* r) {
    if (!r) return 0;
    int l = balancedHeight(r->left);
    if (l < 0) return -1;
    int rr = balancedHeight(r->right);
    if (rr < 0) return -1;
    if (abs(l - rr) > 1) return -1;
    return 1 + max(l, rr);
}

// Assert the properties the judge actually checks, on all three builders, and return the height.
static void checkAll(const vector<int>& vals) {
    int want = 0;
    for (int impl = 0; impl < 3; ++impl) {
        ListNode* head = makeList(vals);
        TreeNode* root = impl == 0   ? Solution().sortedListToBST(head)
                         : impl == 1 ? SolutionArray().sortedListToBST(head)
                                     : SolutionSlowFast().sortedListToBST(head);
        vector<int> got;
        inorder(root, got);
        assert(got == vals);                   // BST property, given the input is sorted
        int h = balancedHeight(root);
        assert(h >= 0);                        // height-balanced at every node
        // A balanced tree over n nodes has height exactly floor(log2(n)) + 1
        int lo = 0;
        while ((1 << lo) <= (int)vals.size()) ++lo;
        assert(h == lo);
        if (impl == 0) want = h;
        else assert(h == want);                // all three produce the same (minimal) height
    }
}

int main() {
    {  // sample: [-10,-3,0,5,9]
        checkAll({-10, -3, 0, 5, 9});
    }
    {  // empty list
        assert(Solution().sortedListToBST(nullptr) == nullptr);
        assert(SolutionArray().sortedListToBST(nullptr) == nullptr);
        assert(SolutionSlowFast().sortedListToBST(nullptr) == nullptr);
    }
    {  // single node
        checkAll({0});
        checkAll({-100000});
    }
    {  // two and three nodes: the smallest cases where the split can go wrong
        checkAll({1, 2});
        checkAll({1, 2, 3});
    }
    {  // duplicates are allowed by the constraints; inorder must still reproduce the list
        checkAll({1, 1, 1, 1, 1, 1, 1});
        checkAll({-5, -5, 0, 0, 0, 7, 7, 7});
    }
    {  // value bounds
        checkAll({-100000, -1, 0, 1, 100000});
    }
    {  // every length up to 64, so both the exact-power-of-two and off-by-one shapes are covered
        for (int n = 1; n <= 64; ++n) {
            vector<int> a(n);
            for (int i = 0; i < n; ++i) a[i] = i * 3 - 50;
            checkAll(a);
        }
    }
    {  // 2 * 10^4 nodes, the stated maximum. Approach 3 is O(n log n) here, still fine.
        int n = 20000;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) a[i] = i - 10000;
        checkAll(a);
    }
    puts("convert-sorted-list-to-binary-search-tree: ok");
}
#endif
