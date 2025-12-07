// construct-binary-tree-from-string | LC 536 | Medium | https://leetcode.com/problems/construct-binary-tree-from-string/
// Approaches: 1) one pass with an explicit stack, O(n) time O(h) space  <- primary
//             2) recursive descent on an index cursor, O(n) time O(h) stack
// Grammar: tree := int ( '(' tree ')' )? ( '(' tree ')' )?   and the whole input may be empty.
// The four cases that break naive parsers, all covered in main():
//   - s == "" must return nullptr, not a node.
//   - a lone root "42" has no parentheses at all, so a parser that keys off '(' never emits it.
//   - "4(2)" is a LEFT-only child. There is no "(2)()" placeholder, so the FIRST subtree is always
//     the left one and you must not attach it to ->right just because you saw one pair.
//   - '-' is a sign, not a separator: "-4(-2)(-6)" must not parse as 4, 2, 6.
// s.length is up to 3*10^4 and nesting costs ~3 chars per level, so the tree can be ~10^4 deep.
// That is why the iterative version is primary: the recursive one is fine on the judge but the
// stack version is the one that cannot blow up.
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode* l, TreeNode* r) : val(x), left(l), right(r) {}
};

// ===== Approach 1: single pass, explicit stack. Time O(n), Space O(h). PRIMARY.
// The stack holds the chain of open ancestors. Rules per character:
//   digit or '-'  -> read the whole integer, make a node, hang it off stack.back() (left if that
//                    slot is free, else right), then push it: it is now the open node.
//   '('           -> nothing to do, the next number already knows who its parent is.
//   ')'           -> the node on top is finished, pop it.
// "left if free, else right" is exactly what makes a left-only child correct without lookahead.
class Solution {
public:
    TreeNode* str2tree(string s) {
        int n = (int)s.size();
        if (n == 0) return nullptr;
        TreeNode* root = nullptr;
        vector<TreeNode*> st;                                  // open ancestors
        for (int i = 0; i < n; ) {
            if (s[i] == ')') { st.pop_back(); ++i; continue; }
            if (s[i] == '(') { ++i; continue; }
            int sign = 1;
            if (s[i] == '-') { sign = -1; ++i; }                // sign, never a delimiter
            long long v = 0;
            while (i < n && isdigit((unsigned char)s[i])) v = v * 10 + (s[i++] - '0');
            TreeNode* node = new TreeNode((int)(sign * v));     // values <= 2^30, fits int
            if (st.empty()) root = node;
            else if (!st.back()->left) st.back()->left = node;  // first subtree is always the left
            else st.back()->right = node;
            st.push_back(node);
        }
        return root;
    }
};

// ===== Approach 2: recursive descent. Time O(n), Space O(h) call stack.
// parse() consumes exactly one `tree` starting at i and leaves i just past it. Reads more like the
// grammar; costs a real call frame per level, which the 3*10^4 length makes worth mentioning.
class SolutionRecursive {
public:
    TreeNode* str2tree(string s) {
        int i = 0;
        return s.empty() ? nullptr : parse(s, i);
    }

private:
    TreeNode* parse(const string& s, int& i) {
        int sign = 1;
        if (s[i] == '-') { sign = -1; ++i; }
        long long v = 0;
        while (i < (int)s.size() && isdigit((unsigned char)s[i])) v = v * 10 + (s[i++] - '0');
        TreeNode* node = new TreeNode((int)(sign * v));
        if (i < (int)s.size() && s[i] == '(') {                 // left subtree
            ++i;
            node->left = parse(s, i);
            ++i;                                                // consume ')'
        }
        if (i < (int)s.size() && s[i] == '(') {                 // right subtree, only if a 2nd pair
            ++i;
            node->right = parse(s, i);
            ++i;
        }
        return node;
    }
};

#ifndef LEETCODE_SUBMIT
static const int NIL = INT_MIN;

// LeetCode's array form: level order with nulls for missing children, trailing nulls trimmed.
static vector<int> levelOrder(TreeNode* root) {
    vector<int> out;
    if (!root) return out;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        TreeNode* cur = q.front();
        q.pop();
        if (!cur) { out.push_back(NIL); continue; }
        out.push_back(cur->val);
        q.push(cur->left);
        q.push(cur->right);
    }
    while (!out.empty() && out.back() == NIL) out.pop_back();
    return out;
}

// Re-serialize back to the input grammar. Round-tripping catches a parser that builds a tree with
// the right multiset of values but the wrong shape (left/right swapped), which levelOrder alone
// can miss on symmetric inputs.
static string serialize(TreeNode* root) {
    if (!root) return "";
    string out = to_string(root->val);
    if (root->left || root->right) out += "(" + serialize(root->left) + ")";
    if (root->right) out += "(" + serialize(root->right) + ")";
    return out;
}

static void check(const string& s, vector<int> want) {
    for (TreeNode* t : {Solution().str2tree(s), SolutionRecursive().str2tree(s)}) {
        assert(levelOrder(t) == want);
        assert(serialize(t) == s);                              // canonical inputs round-trip
    }
}
int main() {
    check("4(2(3)(1))(6(5))", {4, 2, 6, 3, 1, 5});              // sample 1: right child is left-only
    check("4(2(3)(1))(6(5)(7))", {4, 2, 6, 3, 1, 5, 7});        // sample 2: full tree
    check("-4(2(3)(1))(6(5)(7))", {-4, 2, 6, 3, 1, 5, 7});      // sample 3: negative root
    check("", {});                                              // empty input -> nullptr
    check("42", {42});                                          // lone root, no parentheses
    check("4(2)", {4, 2});                                      // LEFT-only child
    check("-4(-2(-3))(-6)", {-4, -2, -6, -3});                  // negatives at every level
    check("1073741824", {1073741824});                          // 2^30, the stated max value
    check("0(0)(0)", {0, 0, 0});                                // zeros: sign handling must not care
    {                                                           // nested left-only children: every
        TreeNode* t = Solution().str2tree("1(2(3(4)))");        // level takes the free-left slot
        for (int want : {1, 2, 3, 4}) {
            assert(t && t->val == want && t->right == nullptr);
            t = t->left;
        }
        assert(t == nullptr);
    }
    {                                                           // stress: ~10^4 deep left spine,
        string s;                                               // length within the 3*10^4 limit
        int depth = 7000;
        for (int i = 0; i < depth; ++i) s += "1(";
        s += "1";
        s += string(depth, ')');
        assert((int)s.size() <= 30000);
        TreeNode* t = Solution().str2tree(s);
        int d = 0;
        for (TreeNode* c = t; c; c = c->left) ++d;
        assert(d == depth + 1);
        assert(serialize(t) == s);
    }
    puts("construct-binary-tree-from-string: ok");
}
#endif
