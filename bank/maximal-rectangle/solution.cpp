// maximal-rectangle | LC 85 | Hard | https://leetcode.com/problems/maximal-rectangle/
// Approaches: 1) enumerate every rectangle O(r^2 c^2)  2) left/right/height DP
//             3) row histograms + monotonic stack <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 3: treat each row as the base of a histogram. Time O(rows*cols), Space O(cols).
// PRIMARY. Reduction: a maximal all-ones rectangle has some bottom row, and above that row it is
// exactly the largest rectangle in the histogram whose bar j is the run of consecutive 1s ending
// at (row, j). So sweep rows, update the heights in O(cols), and solve LC 84 on each.
// The histogram itself is the monotonic stack: the stack holds indices of strictly increasing
// heights, so when h[i] arrives, every taller bar it pops is bounded on the right by i and on the
// left by whatever is under it on the stack. A sentinel value of -1 at i == cols flushes the rest.
class Solution {
public:
    int maximalRectangle(vector<vector<char>>& matrix) {
        if (matrix.empty() || matrix[0].empty()) return 0;
        int m = matrix.size(), n = matrix[0].size();
        vector<int> h(n, 0);
        int best = 0;
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) h[j] = matrix[i][j] == '1' ? h[j] + 1 : 0;
            best = max(best, largestRectangleArea(h));
        }
        return best;
    }

private:
    static int largestRectangleArea(const vector<int>& h) {
        int n = h.size(), best = 0;
        vector<int> st;                                // indices, heights increasing bottom-up
        st.reserve(n + 1);
        for (int i = 0; i <= n; ++i) {
            int cur = (i == n) ? -1 : h[i];            // sentinel shorter than any bar
            while (!st.empty() && h[st.back()] >= cur) {
                int height = h[st.back()];
                st.pop_back();
                int left = st.empty() ? -1 : st.back();
                best = max(best, height * (i - left - 1));
            }
            st.push_back(i);
        }
        return best;
    }
};

// ===== Approach 2: three DP arrays carried down the rows. Time O(rows*cols), Space O(cols).
// height[j] as above; left[j] is the leftmost column the height-height[j] bar can reach, right[j]
// the first column past it. Both are maxed/minned against the previous row, because a taller
// column is also a narrower one. No stack, and it generalizes to "count all rectangles" problems.
// The subtlety: on a '0' cell you must reset left[j] = 0 and right[j] = n, not just height[j],
// otherwise the next row inherits a bound from a rectangle that no longer exists.
class SolutionDP {
public:
    int maximalRectangle(vector<vector<char>>& matrix) {
        if (matrix.empty() || matrix[0].empty()) return 0;
        int m = matrix.size(), n = matrix[0].size();
        vector<int> height(n, 0), left(n, 0), right(n, n);
        int best = 0;
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) height[j] = matrix[i][j] == '1' ? height[j] + 1 : 0;
            for (int j = 0, bound = 0; j < n; ++j) {
                if (matrix[i][j] == '1') left[j] = max(left[j], bound);
                else { left[j] = 0; bound = j + 1; }
            }
            for (int j = n - 1, bound = n; j >= 0; --j) {
                if (matrix[i][j] == '1') right[j] = min(right[j], bound);
                else { right[j] = n; bound = j; }
            }
            for (int j = 0; j < n; ++j) best = max(best, (right[j] - left[j]) * height[j]);
        }
        return best;
    }
};

// ===== Approach 1: every rectangle, tested with a 2D prefix sum. Time O(r^2 c^2), Space O(rc).
// Hopeless at 200x200 (1.6*10^9 rectangles) but it is the definition of the answer, so the tests
// use it as the independent reference on small random grids.
class SolutionBrute {
public:
    int maximalRectangle(vector<vector<char>>& matrix) {
        int m = matrix.size(), n = m ? matrix[0].size() : 0;
        vector<vector<int>> p(m + 1, vector<int>(n + 1, 0));
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j)
                p[i + 1][j + 1] = p[i][j + 1] + p[i + 1][j] - p[i][j] + (matrix[i][j] == '1');
        int best = 0;
        for (int i1 = 0; i1 < m; ++i1)
            for (int i2 = i1; i2 < m; ++i2)
                for (int j1 = 0; j1 < n; ++j1)
                    for (int j2 = j1; j2 < n; ++j2) {
                        int area = (i2 - i1 + 1) * (j2 - j1 + 1);
                        int ones = p[i2 + 1][j2 + 1] - p[i1][j2 + 1] - p[i2 + 1][j1] + p[i1][j1];
                        if (ones == area) best = max(best, area);
                    }
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
static vector<vector<char>> grid(const vector<string>& rows) {
    vector<vector<char>> g;
    for (const string& r : rows) g.push_back(vector<char>(r.begin(), r.end()));
    return g;
}
static void check(const vector<string>& rows, int want) {
    auto a = grid(rows), b = grid(rows), c = grid(rows);
    assert(Solution().maximalRectangle(a) == want);
    assert(SolutionDP().maximalRectangle(b) == want);
    assert(SolutionBrute().maximalRectangle(c) == want);
}
int main() {
    check({"10100", "10111", "11111", "10010"}, 6);   // sample 1
    check({"0"}, 0);                                  // sample 2
    check({"1"}, 1);                                  // sample 3
    check({"00", "00"}, 0);                           // no ones at all
    check({"11", "11"}, 4);                           // all ones
    check({"1111"}, 4);                               // single row
    check({"1", "1", "1"}, 3);                        // single column
    check({"01", "10"}, 1);                           // the greedy "widest run" answer is wrong here
    check({"111", "010", "111"}, 3);                  // two wide bands, no tall rectangle
    check({"0111", "1110", "0111"}, 6);               // best rectangle is not anchored at column 0
    {                                                 // random cross-check against every rectangle
        mt19937 rng(85);
        for (int t = 0; t < 400; ++t) {
            int m = 1 + rng() % 7, n = 1 + rng() % 7;
            vector<string> rows(m, string(n, '0'));
            int density = 1 + rng() % 9;              // sweep sparse to dense grids
            for (int i = 0; i < m; ++i)
                for (int j = 0; j < n; ++j)
                    rows[i][j] = (int)(rng() % 10) < density ? '1' : '0';
            auto a = grid(rows), b = grid(rows), c = grid(rows);
            int want = SolutionBrute().maximalRectangle(c);
            assert(Solution().maximalRectangle(a) == want);
            assert(SolutionDP().maximalRectangle(b) == want);
        }
    }
    {                                                 // 200x200 at the stated limit, all ones
        vector<vector<char>> g(200, vector<char>(200, '1'));
        auto g2 = g;
        assert(Solution().maximalRectangle(g) == 40000);
        assert(SolutionDP().maximalRectangle(g2) == 40000);
    }
    {                                                 // 200x200 random: the two fast versions agree
        mt19937 rng(2);
        vector<vector<char>> g(200, vector<char>(200));
        for (auto& row : g) for (char& ch : row) ch = (rng() % 4) ? '1' : '0';
        auto g2 = g;
        assert(Solution().maximalRectangle(g) == SolutionDP().maximalRectangle(g2));
    }
    puts("maximal-rectangle: ok");
}
#endif
