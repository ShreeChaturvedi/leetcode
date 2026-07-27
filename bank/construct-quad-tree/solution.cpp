// construct-quad-tree | LC 427 | Medium | https://leetcode.com/problems/construct-quad-tree/
// Approaches: 1) recurse to the four children first, collapse when all four come back equal leaves  <- primary
//             2) top-down, uniformity of a square answered in O(1) from a 2D prefix sum
//             3) top-down with a plain rescan of the square, the version you write first
// C++ only: the recursion is the whole content and it reads identically anywhere.
#include <bits/stdc++.h>
using namespace std;

// LeetCode already declares Node; repeated here so the file compiles standalone.
// Paste from `class Solution` down.
class Node {
public:
    bool val;
    bool isLeaf;
    Node* topLeft;
    Node* topRight;
    Node* bottomLeft;
    Node* bottomRight;

    Node() : val(false), isLeaf(false), topLeft(nullptr), topRight(nullptr),
             bottomLeft(nullptr), bottomRight(nullptr) {}
    Node(bool _val, bool _isLeaf) : val(_val), isLeaf(_isLeaf), topLeft(nullptr), topRight(nullptr),
             bottomLeft(nullptr), bottomRight(nullptr) {}
    Node(bool _val, bool _isLeaf, Node* _topLeft, Node* _topRight, Node* _bottomLeft, Node* _bottomRight)
        : val(_val), isLeaf(_isLeaf), topLeft(_topLeft), topRight(_topRight),
          bottomLeft(_bottomLeft), bottomRight(_bottomRight) {}
};

// ===== Approach 1: build children, then collapse. Time O(n^2), Space O(n^2) output. PRIMARY.
// Turn the definition inside out. Instead of asking "is this square uniform" before splitting, always
// split down to single cells (which are trivially leaves) and merge on the way back up: a square is
// uniform exactly when all four of its quadrants came back as LEAVES carrying the same val. That
// makes the uniformity test O(1) per node with no precomputation, so the total is one unit of work
// per node and there are (4^(x+1) - 1) / 3 < (4/3) n^2 nodes.
//
// The collapse condition needs both halves. Comparing only the four vals is the bug: an internal
// node's val is unconstrained ("you can assign the val to True or False when isLeaf is False"), so
// four children whose vals happen to agree can still include a non-uniform one. See
// SolutionWrongMerge below for the grid that separates them; neither official example does.
//
// n is 2^x with 0 <= x <= 6, so n is 1..64 and the split is always exact -- no odd sizes, no
// rounding, and the x = 0 case (a single cell) is just the recursion's base case.
class Solution {
public:
    Node* construct(vector<vector<int>>& grid) {
        return go(grid, 0, 0, (int)grid.size());
    }
private:
    Node* go(const vector<vector<int>>& g, int r, int c, int size) {
        if (size == 1) return new Node(g[r][c] == 1, true);
        int h = size / 2;
        Node* tl = go(g, r,     c,     h);
        Node* tr = go(g, r,     c + h, h);
        Node* bl = go(g, r + h, c,     h);
        Node* br = go(g, r + h, c + h, h);
        if (tl->isLeaf && tr->isLeaf && bl->isLeaf && br->isLeaf &&
            tl->val == tr->val && tr->val == bl->val && bl->val == br->val) {
            bool v = tl->val;
            delete tl; delete tr; delete bl; delete br;
            return new Node(v, true);
        }
        return new Node(true, false, tl, tr, bl, br);      // internal: val is free, true by convention
    }
};

// ===== Approach 2: top-down with a 2D prefix sum. Time O(n^2), Space O(n^2).
// The literal reading of the construction rules: test the square for uniformity, stop if uniform,
// otherwise split. Prefix sums make the test O(1) -- a square of area a is all 1s iff its sum is a
// and all 0s iff its sum is 0 -- so this matches the merge version's complexity by a different route
// and is the shape to reach for when the recursion needs to stop early on a huge uniform region.
class SolutionPrefix {
    vector<vector<int>> ps;                                // ps[r][c] = sum of grid[0..r) x [0..c)

    int rectSum(int r, int c, int size) const {
        return ps[r + size][c + size] - ps[r][c + size] - ps[r + size][c] + ps[r][c];
    }
    Node* go(int r, int c, int size) {
        int s = rectSum(r, c, size), area = size * size;
        if (s == 0) return new Node(false, true);
        if (s == area) return new Node(true, true);
        int h = size / 2;                                  // s is strictly between, so size > 1
        return new Node(true, false, go(r, c, h), go(r, c + h, h), go(r + h, c, h), go(r + h, c + h, h));
    }
public:
    Node* construct(vector<vector<int>>& grid) {
        int n = grid.size();
        ps.assign(n + 1, vector<int>(n + 1, 0));
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                ps[i + 1][j + 1] = grid[i][j] + ps[i][j + 1] + ps[i + 1][j] - ps[i][j];
        return go(0, 0, n);
    }
};

// ===== Approach 3: top-down, rescanning each square. Time O(n^2 log n), Space O(log n) stack.
// What you write first, and it is fine here: n <= 64 makes the worst case ~64*64*7 = 28672 cell
// reads. Every cell is re-examined once per level of the recursion, which is the cost the prefix sum
// removes. Kept because seeing the rescan is what motivates approach 2.
class SolutionScan {
public:
    Node* construct(vector<vector<int>>& grid) {
        return go(grid, 0, 0, (int)grid.size());
    }
private:
    Node* go(const vector<vector<int>>& g, int r, int c, int size) {
        bool uniform = true;
        for (int i = r; i < r + size && uniform; ++i)
            for (int j = c; j < c + size; ++j)
                if (g[i][j] != g[r][c]) { uniform = false; break; }
        if (uniform) return new Node(g[r][c] == 1, true);
        int h = size / 2;
        return new Node(true, false, go(g, r, c, h), go(g, r, c + h, h),
                        go(g, r + h, c, h), go(g, r + h, c + h, h));
    }
};

// ===== WRONG on purpose: collapses four children whose vals agree, without checking they are leaves.
// It passes both official examples. Example 1 is a 2x2 checkerboard whose four leaves are 0,1,1,0,
// so the vals disagree and nothing merges. Example 2's root sees vals 1, <internal>, 1, 0 -- the
// bottomRight 0 blocks the merge -- and its topRight sees 0,0,1,1. So neither example ever puts four
// equal vals in front of this test with an internal node among them.
// The separating grid is the 4x4 in main(): topLeft, topRight and bottomLeft are uniform 1s and
// bottomRight is a mixed 2x2 whose internal node carries the conventional val = true. All four vals
// read as 1, so this returns a single leaf claiming the whole 4x4 is 1s, discarding two zeros.
class SolutionWrongMerge {
public:
    Node* construct(vector<vector<int>>& grid) {
        return go(grid, 0, 0, (int)grid.size());
    }
private:
    Node* go(const vector<vector<int>>& g, int r, int c, int size) {
        if (size == 1) return new Node(g[r][c] == 1, true);
        int h = size / 2;
        Node* tl = go(g, r, c, h);
        Node* tr = go(g, r, c + h, h);
        Node* bl = go(g, r + h, c, h);
        Node* br = go(g, r + h, c + h, h);
        if (tl->val == tr->val && tr->val == bl->val && bl->val == br->val)   // isLeaf never checked
            return new Node(tl->val, true);
        return new Node(true, false, tl, tr, bl, br);
    }
};

#ifndef LEETCODE_SUBMIT
static Node* leaf(bool v) { return new Node(v, true); }
static Node* inner(Node* tl, Node* tr, Node* bl, Node* br) { return new Node(true, false, tl, tr, bl, br); }

// Structural comparison, not serialized strings. Two things force it: an internal node's val is
// explicitly unconstrained by the statement, so it must not be compared, and the level-order format
// LeetCode prints is only a rendering of the structure. So: isLeaf must match everywhere, val must
// match on leaves only, and the four children must match pairwise and in order.
static bool same(Node* a, Node* b) {
    if (!a || !b) return a == b;
    if (a->isLeaf != b->isLeaf) return false;
    if (a->isLeaf) return a->val == b->val;                // no children to compare
    return same(a->topLeft, b->topLeft) && same(a->topRight, b->topRight)
        && same(a->bottomLeft, b->bottomLeft) && same(a->bottomRight, b->bottomRight);
}
static int countNodes(Node* a) {
    if (!a) return 0;
    return 1 + countNodes(a->topLeft) + countNodes(a->topRight)
             + countNodes(a->bottomLeft) + countNodes(a->bottomRight);
}
// Independent oracle: read the grid back out of the tree, cell by cell, and compare to the input.
// Catches any tree that is well shaped but describes the wrong picture.
static bool decodesTo(Node* t, const vector<vector<int>>& g) {
    int n = g.size();
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) {
            Node* cur = t;
            int r = 0, c = 0, size = n;
            while (!cur->isLeaf) {
                int h = size / 2;
                bool bottom = i >= r + h, right = j >= c + h;
                cur = bottom ? (right ? cur->bottomRight : cur->bottomLeft)
                             : (right ? cur->topRight    : cur->topLeft);
                if (bottom) r += h;
                if (right) c += h;
                size = h;
            }
            if ((int)cur->val != g[i][j]) return false;
        }
    return true;
}

static void check(vector<vector<int>> grid, Node* want) {
    Node* a = Solution().construct(grid);
    Node* b = SolutionPrefix().construct(grid);
    Node* c = SolutionScan().construct(grid);
    assert(same(a, want));
    assert(same(b, want));
    assert(same(c, want));
    assert(decodesTo(a, grid));
}

int main() {
    {   // sample 1: [[0,1],[1,0]] -> internal, four leaves 0,1,1,0 in tl,tr,bl,br order.
        // Serialized by LeetCode as [[0,1],[1,0],[1,1],[1,1],[1,0]].
        check({{0, 1}, {1, 0}}, inner(leaf(false), leaf(true), leaf(true), leaf(false)));
    }
    {   // sample 2: the 8x8. topLeft, bottomLeft uniform 1s; bottomRight uniform 0s; topRight splits
        // into 0,0,1,1. Serialized as [[0,1],[1,1],[0,1],[1,1],[1,0],null x4,[1,0],[1,0],[1,1],[1,1]].
        vector<vector<int>> g{
            {1, 1, 1, 1, 0, 0, 0, 0},
            {1, 1, 1, 1, 0, 0, 0, 0},
            {1, 1, 1, 1, 1, 1, 1, 1},
            {1, 1, 1, 1, 1, 1, 1, 1},
            {1, 1, 1, 1, 0, 0, 0, 0},
            {1, 1, 1, 1, 0, 0, 0, 0},
            {1, 1, 1, 1, 0, 0, 0, 0},
            {1, 1, 1, 1, 0, 0, 0, 0}};
        Node* want = inner(leaf(true),
                           inner(leaf(false), leaf(false), leaf(true), leaf(true)),
                           leaf(true),
                           leaf(false));
        check(g, want);
        assert(countNodes(Solution().construct(g)) == 9);
    }
    check({{0}}, leaf(false));                     // x = 0, the stated minimum: n = 1
    check({{1}}, leaf(true));
    check({{1, 1}, {1, 1}}, leaf(true));           // uniform 2x2 collapses to one leaf
    check({{0, 0}, {0, 0}}, leaf(false));
    {   // uniform 64x64, the stated maximum: the answer is a single leaf, one node for 4096 cells
        vector<vector<int>> g(64, vector<int>(64, 1));
        check(g, leaf(true));
        assert(countNodes(Solution().construct(g)) == 1);
    }
    {   // the grid that separates the merge-without-checking-isLeaf bug. Three uniform-1 quadrants
        // plus a mixed bottomRight, so all four child vals read as 1 under the val = true convention.
        vector<vector<int>> g{
            {1, 1, 1, 1},
            {1, 1, 1, 1},
            {1, 1, 1, 0},
            {1, 1, 0, 1}};
        Node* want = inner(leaf(true), leaf(true), leaf(true),
                           inner(leaf(true), leaf(false), leaf(false), leaf(true)));
        check(g, want);

        SolutionWrongMerge w;
        vector<vector<int>> s1{{0, 1}, {1, 0}};
        assert(same(w.construct(s1), inner(leaf(false), leaf(true), leaf(true), leaf(false))));
        vector<vector<int>> s2{
            {1, 1, 1, 1, 0, 0, 0, 0},
            {1, 1, 1, 1, 0, 0, 0, 0},
            {1, 1, 1, 1, 1, 1, 1, 1},
            {1, 1, 1, 1, 1, 1, 1, 1},
            {1, 1, 1, 1, 0, 0, 0, 0},
            {1, 1, 1, 1, 0, 0, 0, 0},
            {1, 1, 1, 1, 0, 0, 0, 0},
            {1, 1, 1, 1, 0, 0, 0, 0}};
        assert(same(w.construct(s2), inner(leaf(true),
                                           inner(leaf(false), leaf(false), leaf(true), leaf(true)),
                                           leaf(true), leaf(false))));   // both samples pass
        Node* bad = w.construct(g);
        assert(bad->isLeaf && bad->val == true);                         // should be internal
        assert(!decodesTo(bad, g));                                      // it loses the two zeros
    }
    {   // 64x64 checkerboard: nothing merges anywhere, so the tree is complete to depth 6.
        // (4^7 - 1) / 3 = 5461 nodes, the worst case the constraints allow.
        vector<vector<int>> g(64, vector<int>(64));
        for (int i = 0; i < 64; ++i)
            for (int j = 0; j < 64; ++j) g[i][j] = (i + j) & 1;
        Node* a = Solution().construct(g);
        assert(countNodes(a) == 5461);
        assert(!a->isLeaf);
        assert(decodesTo(a, g));
        assert(same(a, SolutionPrefix().construct(g)));
        assert(same(a, SolutionScan().construct(g)));
    }
    {   // random grids at every legal n, all three approaches agreeing and every tree decoding back
        // to its own input. The bias toward long runs of one value makes real merges happen.
        mt19937 rng(427);
        for (int trial = 0; trial < 400; ++trial) {
            int n = 1 << (int)(rng() % 7);                  // n = 2^x, 0 <= x <= 6
            vector<vector<int>> g(n, vector<int>(n));
            int bias = 1 + (int)(rng() % 8);
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j) g[i][j] = ((int)(rng() % 9) < bias) ? 1 : 0;
            Node* a = Solution().construct(g);
            assert(same(a, SolutionPrefix().construct(g)));
            assert(same(a, SolutionScan().construct(g)));
            assert(decodesTo(a, g));
        }
    }
    puts("construct-quad-tree: ok");
}
#endif
