#include <cassert>
#include <cstddef>
#include <optional>
#include <queue>
#include <vector>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
};

// build a tree from a level-order list, std::nullopt marks an absent child
TreeNode* build(const std::vector<std::optional<int>>& vals) {
    if (vals.empty() || !vals[0].has_value()) {
        return nullptr;
    }
    TreeNode* root = new TreeNode{*vals[0], nullptr, nullptr};
    std::queue<TreeNode*> q;
    q.push(root);
    std::size_t i = 1;
    while (!q.empty() && i < vals.size()) {
        TreeNode* node = q.front();
        q.pop();
        if (i < vals.size() && vals[i].has_value()) {
            node->left = new TreeNode{*vals[i], nullptr, nullptr};
            q.push(node->left);
        }
        ++i;
        if (i < vals.size() && vals[i].has_value()) {
            node->right = new TreeNode{*vals[i], nullptr, nullptr};
            q.push(node->right);
        }
        ++i;
    }
    return root;
}

void free_tree(TreeNode* root) {
    if (root == nullptr) {
        return;
    }
    free_tree(root->left);
    free_tree(root->right);
    delete root;
}

// inorder yields sorted values, tick k down and freeze at the kth
void inorder(TreeNode* node, int& k, int& answer) {
    if (node == nullptr) {
        return;
    }
    inorder(node->left, k, answer);
    if (k == 0) {
        return;                        // found, stop unwinding
    }
    --k;
    if (k == 0) {
        answer = node->val;            // this is the kth smallest
        return;
    }
    inorder(node->right, k, answer);
}

int kth_smallest(TreeNode* root, int k) {
    int answer = 0;
    inorder(root, k, answer);
    return answer;
}

int main() {
    const std::optional<int> _ = std::nullopt;

    TreeNode* a = build({3, 1, 4, _, 2});
    assert(kth_smallest(a, 1) == 1);                            // leftmost, smallest
    assert(kth_smallest(a, 2) == 2);
    assert(kth_smallest(a, 4) == 4);                            // k == n, largest
    free_tree(a);

    TreeNode* b = build({5, 3, 6, 2, 4, _, _, 1});             // the animated tree
    assert(kth_smallest(b, 3) == 3);
    assert(kth_smallest(b, 1) == 1);
    assert(kth_smallest(b, 6) == 6);
    free_tree(b);

    TreeNode* c = build({1});                                   // single node
    assert(kth_smallest(c, 1) == 1);
    free_tree(c);

    TreeNode* d = build({2, 1, 3});                             // balanced, kth in the middle
    assert(kth_smallest(d, 2) == 2);
    free_tree(d);

    return 0;
}
