// PITFALL PROOF: deserialize with the cursor passed by value. Compiles clean,
// rebuilds the wrong tree. Each call advances only its own copy of pos, so the
// right subtree re-reads the tokens the left subtree already consumed.
#include <cassert>
#include <cstddef>
#include <sstream>
#include <string>
#include <vector>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
};

void free_tree(TreeNode* root) {
    if (root == nullptr) {
        return;
    }
    free_tree(root->left);
    free_tree(root->right);
    delete root;
}

// BUG: pos is a by-value copy, not a shared reference
TreeNode* read(const std::vector<std::string>& tok, std::size_t pos) {
    std::string t = tok[pos++];
    if (t == "#") {
        return nullptr;
    }
    TreeNode* node = new TreeNode{std::stoi(t), nullptr, nullptr};
    node->left = read(tok, pos);
    node->right = read(tok, pos);
    return node;
}

TreeNode* deserialize(const std::string& data) {
    std::vector<std::string> tok;
    std::istringstream in(data);
    std::string t;
    while (in >> t) {
        tok.push_back(t);
    }
    return read(tok, 0);
}

int main() {
    // correct string for the tree 1 with children 2 and 3 (both leaves)
    TreeNode* root = deserialize("1 2 # # 3 # #");
    assert(root->val == 1);
    assert(root->left->val == 2);
    // the right child restarts from the left child's position and re-reads "2":
    assert(root->right->val == 2);            // should be 3, siblings re-consumed
    free_tree(root);
    return 0;
}
