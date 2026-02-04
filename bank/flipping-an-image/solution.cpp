// flipping-an-image | LC 832 | Easy | https://leetcode.com/problems/flipping-an-image/
// Approaches: 1) in-place two pointers, one pass per row  <- primary  2) reverse then invert, two passes
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two pointers per row, swap and invert in the same step. Time O(n^2) (every
// cell is touched once), Space O(1) beyond the output, which is the input reused. PRIMARY.
//
// Reverse-then-invert is two passes and a value that lands in its final slot still has to be read
// back and flipped. Doing both at once: the element that ends up at l is the inverse of what was
// at r, and vice versa, so one cross-assignment finishes both cells.
//
// The case people drop is the middle element of an odd-length row. `while (l < r)` never visits
// it, because reversing leaves it in place, but inverting still has to happen. n can be odd (the
// constraint is 1 <= n <= 20, and n = 1 is the smallest odd case: [[1]] -> [[0]]). After the loop
// l == r exactly when the row length is odd, so one guarded flip covers it.
//
// `x ^ 1` is the invert: entries are guaranteed to be 0 or 1, so the xor is exact. `1 - x` reads
// the same; `!x` also works but leans on int-to-bool conversion.
class Solution {
public:
    vector<vector<int>> flipAndInvertImage(vector<vector<int>>& image) {
        for (auto& row : image) {
            int l = 0, r = (int)row.size() - 1;
            while (l < r) {
                int a = row[l] ^ 1, b = row[r] ^ 1;   // read both before writing either
                row[l++] = b;
                row[r--] = a;
            }
            if (l == r) row[l] ^= 1;   // odd length: the untouched middle still needs inverting
        }
        return image;
    }
};

// ===== Approach 2: the literal statement, reverse each row then invert every cell. Time O(n^2),
// Space O(1) in place. Kept because it is the definition and therefore the test oracle: it cannot
// have the odd-middle bug, since the invert pass visits every index unconditionally.
class SolutionTwoPass {
public:
    vector<vector<int>> flipAndInvertImage(vector<vector<int>>& image) {
        for (auto& row : image) {
            reverse(row.begin(), row.end());
            for (int& x : row) x ^= 1;
        }
        return image;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<vector<int>> in, vector<vector<int>> want) {
    auto a = in, b = in;
    assert(Solution().flipAndInvertImage(a) == want);
    assert(SolutionTwoPass().flipAndInvertImage(b) == want);
}

int main() {
    // example 1, n = 3 (odd, so the middle column of every row goes through the l == r branch)
    check({{1, 1, 0}, {1, 0, 1}, {0, 0, 0}}, {{1, 0, 0}, {0, 1, 0}, {1, 1, 1}});
    // example 2, n = 4 (even, the l == r branch never fires)
    check({{1, 1, 0, 0}, {1, 0, 0, 1}, {0, 1, 1, 1}, {1, 0, 1, 0}},
          {{1, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 1}, {1, 0, 1, 0}});

    // n = 1, the smallest legal input and the purest form of the dropped-middle bug: a version
    // with only `while (l < r)` returns the input unchanged here.
    check({{1}}, {{0}});
    check({{0}}, {{1}});

    // n = 3, a row whose middle is the only cell that changes under reverse (0,x,0 and 1,x,1)
    check({{0, 0, 0}}, {{1, 1, 1}});   // 1x3 is not square, but the per-row logic is what is tested
    check({{1, 0, 1}, {0, 1, 0}, {1, 1, 1}}, {{0, 1, 0}, {1, 0, 1}, {0, 0, 0}});

    // a palindromic odd row: reversing is a no-op, so the answer is purely the inversion, which
    // isolates the middle-element flip from the swap
    check({{1, 0, 0, 0, 1}}, {{0, 1, 1, 1, 0}});

    // all zeros and all ones at the maximum n = 20
    {
        vector<vector<int>> zeros(20, vector<int>(20, 0)), ones(20, vector<int>(20, 1));
        check(zeros, ones);
        check(ones, zeros);
    }

    // exhaustive over every row of every odd and even length up to 12, against an independent
    // oracle built straight from the statement's two-step definition
    {
        for (int n = 1; n <= 12; ++n) {
            for (int mask = 0; mask < (1 << n); ++mask) {
                vector<int> row(n);
                for (int i = 0; i < n; ++i) row[i] = (mask >> i) & 1;
                vector<int> want(n);
                for (int i = 0; i < n; ++i) want[i] = row[n - 1 - i] ^ 1;
                vector<vector<int>> img{row};
                assert(Solution().flipAndInvertImage(img) == vector<vector<int>>{want});
            }
        }
    }

    // random n x n at and below the stated limit, both variants agreeing
    {
        mt19937 rng(832);
        for (int t = 0; t < 500; ++t) {
            int n = 1 + (int)(rng() % 20);
            vector<vector<int>> img(n, vector<int>(n));
            for (auto& r : img) for (int& x : r) x = (int)(rng() & 1);
            auto a = img, b = img;
            assert(Solution().flipAndInvertImage(a) == SolutionTwoPass().flipAndInvertImage(b));
        }
    }

    puts("flipping-an-image: ok");
}
#endif
