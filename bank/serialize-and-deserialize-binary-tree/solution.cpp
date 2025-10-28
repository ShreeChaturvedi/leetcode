// serialize-and-deserialize-binary-tree | LC 297 | Hard | https://leetcode.com/problems/serialize-and-deserialize-binary-tree/
// Approaches: 1) preorder DFS with explicit null markers O(n)  <- primary
//             2) level-order BFS with null markers O(n)
// C++ only: the encoding choice is the whole problem and it is language independent.
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

// ===== Approach 1: preorder with '#' for null. Time O(n) both ways, Space O(n). PRIMARY.
// Preorder alone is ambiguous (many trees share one preorder), so every missing child is written
// out as '#'. With the nulls present, the recursion consumes tokens in exactly the order it wrote
// them, so deserialize needs no index math beyond one cursor. Values are up to 4 characters plus a
// sign, so the ',' delimiter is not optional: "12" and "1","2" must not collide.
class Codec {
public:
    string serialize(TreeNode* root) {
        string out;
        write(root, out);
        return out;
    }
    TreeNode* deserialize(string data) {
        size_t cursor = 0;
        return read(data, cursor);
    }
private:
    void write(TreeNode* node, string& out) {
        if (!node) { out += "#,"; return; }
        out += to_string(node->val);
        out += ',';
        write(node->left, out);
        write(node->right, out);
    }
    TreeNode* read(const string& s, size_t& cursor) {
        size_t end = s.find(',', cursor);
        string tok = s.substr(cursor, end - cursor);
        cursor = end + 1;
        if (tok == "#") return nullptr;
        TreeNode* node = new TreeNode(stoi(tok));
        node->left = read(s, cursor);
        node->right = read(s, cursor);
        return node;
    }
};

// ===== Approach 2: level order, the format LeetCode itself prints. Time O(n), Space O(n).
// Worth having because it is iterative: n can be 1e4 and a skewed tree makes the preorder codec
// recurse 1e4 deep on both ends. Nulls are queued and emitted so the parent/child pairing stays
// positional; unlike LeetCode's display format, trailing nulls are not trimmed.
class CodecBFS {
public:
    string serialize(TreeNode* root) {
        if (!root) return "";
        string out;
        queue<TreeNode*> q;
        q.push(root);
        while (!q.empty()) {
            TreeNode* cur = q.front(); q.pop();
            if (!cur) { out += "#,"; continue; }
            out += to_string(cur->val);
            out += ',';
            q.push(cur->left);
            q.push(cur->right);
        }
        return out;
    }
    TreeNode* deserialize(string data) {
        if (data.empty()) return nullptr;
        stringstream ss(data);
        string tok;
        getline(ss, tok, ',');
        TreeNode* root = new TreeNode(stoi(tok));
        queue<TreeNode*> q;
        q.push(root);
        while (!q.empty() && getline(ss, tok, ',')) {
            TreeNode* cur = q.front(); q.pop();
            if (tok != "#") { cur->left = new TreeNode(stoi(tok)); q.push(cur->left); }
            if (!getline(ss, tok, ',')) break;
            if (tok != "#") { cur->right = new TreeNode(stoi(tok)); q.push(cur->right); }
        }
        return root;
    }
};

#ifndef LEETCODE_SUBMIT
// ---- test scaffolding: LeetCode level-order array (with nulls) -> tree.
static const optional<int> null = nullopt;
static TreeNode* build(initializer_list<optional<int>> vals) {
    vector<optional<int>> a(vals);
    if (a.empty() || !a[0]) return nullptr;
    TreeNode* root = new TreeNode(*a[0]);
    queue<TreeNode*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < a.size()) {
        TreeNode* cur = q.front(); q.pop();
        if (i < a.size() && a[i]) { cur->left  = new TreeNode(*a[i]); q.push(cur->left);  }
        ++i;
        if (i < a.size() && a[i]) { cur->right = new TreeNode(*a[i]); q.push(cur->right); }
        ++i;
    }
    return root;
}

static bool same(TreeNode* a, TreeNode* b) {
    if (!a || !b) return a == b;
    return a->val == b->val && same(a->left, b->left) && same(a->right, b->right);
}

// The encoding is the codec's own choice, so the only thing worth asserting is that the ROUND TRIP
// reproduces the structure. Never compare serialized strings across codecs.
static void roundTrip(TreeNode* root) {
    {
        Codec ser, deser;
        string s = ser.serialize(root);
        TreeNode* back = deser.deserialize(s);
        assert(same(root, back));
        assert(ser.serialize(back) == s);        // encode -> decode -> encode is stable
    }
    {
        CodecBFS ser, deser;
        string s = ser.serialize(root);
        TreeNode* back = deser.deserialize(s);
        assert(same(root, back));
        assert(ser.serialize(back) == s);
    }
}

int main() {
    roundTrip(build({1, 2, 3, null, null, 4, 5}));         // sample 1
    roundTrip(build({}));                                  // sample 2, empty tree
    roundTrip(build({1}));                                 // single node
    roundTrip(build({-1000, 1000, 0}));                    // the value range bounds, including 0
    roundTrip(build({1, 2, null, 3, null, 4}));            // left-skewed, holes on the right
    roundTrip(build({1, null, 2, null, 3, null, 4}));      // right-skewed
    roundTrip(build({5, 3, 8, 1, 4, 7, 9, null, 2}));      // full-ish tree with one odd leaf
    roundTrip(build({1, 1, 1, 1, 1, 1, 1}));               // duplicate values everywhere
    {                                                      // 10000-node left chain, the stated limit
        TreeNode* root = new TreeNode(0);
        TreeNode* cur = root;
        for (int i = 1; i < 10000; ++i) { cur->left = new TreeNode(i % 1001 - 500); cur = cur->left; }
        roundTrip(root);
    }
    {                                                      // randomized shapes and values
        mt19937 rng(297);
        for (int trial = 0; trial < 300; ++trial) {
            int n = 1 + (int)(rng() % 30);
            vector<TreeNode*> nodes{new TreeNode((int)(rng() % 2001) - 1000)};
            for (int i = 1; i < n; ++i) {
                TreeNode* fresh = new TreeNode((int)(rng() % 2001) - 1000);
                while (true) {
                    TreeNode* p = nodes[rng() % nodes.size()];
                    if (rng() % 2) { if (!p->left)  { p->left  = fresh; break; } }
                    else           { if (!p->right) { p->right = fresh; break; } }
                }
                nodes.push_back(fresh);
            }
            roundTrip(nodes[0]);
        }
    }
    puts("serialize-and-deserialize-binary-tree: ok");
}
#endif
