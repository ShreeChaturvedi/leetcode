#include <cassert>
#include <cstddef>
#include <optional>
#include <queue>
#include <sstream>
#include <string>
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

// two trees are identical iff same shape and same value at every position
bool same(const TreeNode* a, const TreeNode* b) {
    if (a == nullptr || b == nullptr) {
        return a == b;
    }
    return a->val == b->val && same(a->left, b->left) && same(a->right, b->right);
}

// serialize: preorder, "#" marks a null, a space follows every token
void write(const TreeNode* node, std::string& out) {
    if (node == nullptr) {
        out += "# ";                         // null marker preserves the shape
        return;
    }
    out += std::to_string(node->val) + " ";
    write(node->left, out);                  // whole left subtree first
    write(node->right, out);                 // then the whole right subtree
}

std::string serialize(const TreeNode* root) {
    std::string out;
    write(root, out);
    return out;
}

// deserialize: ONE cursor pos, shared by reference across every call
TreeNode* read(const std::vector<std::string>& tok, std::size_t& pos) {
    std::string t = tok[pos++];              // take one token, advance pos
    if (t == "#") {
        return nullptr;                      // a null, build nothing here
    }
    TreeNode* node = new TreeNode{std::stoi(t), nullptr, nullptr};
    node->left = read(tok, pos);             // left claims its tokens first
    node->right = read(tok, pos);            // right resumes where left stopped
    return node;
}

TreeNode* deserialize(const std::string& data) {
    std::vector<std::string> tok;
    std::istringstream in(data);
    std::string t;
    while (in >> t) {
        tok.push_back(t);
    }
    if (tok.empty()) {
        return nullptr;
    }
    std::size_t pos = 0;
    return read(tok, pos);
}

int main() {
    // example: [1,2,3,null,null,4,5]
    TreeNode* a = build({1, 2, 3, std::nullopt, std::nullopt, 4, 5});
    assert(serialize(a) == "1 2 # # 3 4 # # 5 # # ");
    TreeNode* a2 = deserialize(serialize(a));
    assert(same(a, a2));                      // exact round trip
    free_tree(a);
    free_tree(a2);

    // empty tree
    TreeNode* e = build({});
    assert(serialize(e) == "# ");
    TreeNode* e2 = deserialize(serialize(e));
    assert(e2 == nullptr);
    free_tree(e);
    free_tree(e2);

    // single node
    TreeNode* s = build({7});
    assert(serialize(s) == "7 # # ");
    TreeNode* s2 = deserialize(serialize(s));
    assert(same(s, s2));
    free_tree(s);
    free_tree(s2);

    // edge case: negative and multi-digit values need the delimiter to survive
    TreeNode* m = build({12, -300, 45, std::nullopt, 6});
    assert(serialize(m) == "12 -300 # 6 # # 45 # # ");
    TreeNode* m2 = deserialize(serialize(m));
    assert(same(m, m2));
    assert(m2->left->val == -300);            // negative preserved
    assert(m2->left->right->val == 6);        // shape preserved through the null
    free_tree(m);
    free_tree(m2);

    return 0;
}
