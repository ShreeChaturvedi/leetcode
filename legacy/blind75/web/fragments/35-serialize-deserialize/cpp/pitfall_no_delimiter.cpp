// PITFALL PROOF: serialize with no separator between tokens. Compiles clean,
// produces an ambiguous string. The bug is purely the two missing " " suffixes.
#include <cassert>
#include <string>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
};

// BUG: appends the value and "#" with nothing after them
void write(const TreeNode* node, std::string& out) {
    if (node == nullptr) {
        out += "#";                    // no space after the marker
        return;
    }
    out += std::to_string(node->val);  // no space after the value
    write(node->left, out);
    write(node->right, out);
}

std::string serialize(const TreeNode* root) {
    std::string out;
    write(root, out);
    return out;
}

int main() {
    // tree: 1 with left child 12, right null
    TreeNode n12{12, nullptr, nullptr};
    TreeNode root{1, &n12, nullptr};
    // 1, then 12, then 12's two nulls, then 1's right null:
    // the values 1 and 12 fuse into "112" and no reader can split them back.
    assert(serialize(&root) == "112###");
    return 0;
}
