// pascals-triangle | LC 118 | Easy | https://leetcode.com/problems/pascals-triangle/
// Approaches: 1) each row from the previous one O(n^2) <- primary  2) binomial coefficients per entry O(n^2)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: build row i from row i-1. Time O(numRows^2), Space O(1) extra. PRIMARY.
// Row i has i+1 entries, ends are 1, and interior entry j is prev[j-1] + prev[j].
class Solution {
public:
    vector<vector<int>> generate(int numRows) {
        vector<vector<int>> tri;
        tri.reserve(numRows);
        for (int i = 0; i < numRows; ++i) {
            vector<int> row(i + 1, 1);                    // both ends are already 1
            for (int j = 1; j < i; ++j)
                row[j] = tri[i - 1][j - 1] + tri[i - 1][j];
            tri.push_back(move(row));
        }
        return tri;
    }
};

// ===== Approach 2: entry (i, j) is C(i, j), built multiplicatively along the row.
// Time O(numRows^2), Space O(1) extra. C(i, j) = C(i, j-1) * (i - j + 1) / j, exact at every step
// because C(i, j-1) * (i - j + 1) is always divisible by j. long long keeps the product safe;
// the largest value itself is C(29, 14) = 77558760, which fits in int.
class SolutionBinomial {
public:
    vector<vector<int>> generate(int numRows) {
        vector<vector<int>> tri;
        tri.reserve(numRows);
        for (int i = 0; i < numRows; ++i) {
            vector<int> row(i + 1);
            long long c = 1;
            for (int j = 0; j <= i; ++j) {
                row[j] = (int)c;
                c = c * (i - j) / (j + 1);
            }
            tri.push_back(move(row));
        }
        return tri;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(int numRows, vector<vector<int>> want) {
    assert(Solution().generate(numRows) == want);
    assert(SolutionBinomial().generate(numRows) == want);
}
int main() {
    check(5, {{1}, {1, 1}, {1, 2, 1}, {1, 3, 3, 1}, {1, 4, 6, 4, 1}});   // sample
    check(1, {{1}});                                                      // n at the lower bound
    check(2, {{1}, {1, 1}});                                              // no interior entry yet
    {                                                                     // n at the stated limit
        auto tri = Solution().generate(30);
        assert(tri.size() == 30 && tri[29].size() == 30);
        assert(tri[29][14] == 77558760);                                  // C(29, 14), the largest entry
        assert(tri[29] == SolutionBinomial().generate(30)[29]);
        for (auto& row : tri)                                             // every row sums to 2^i
            assert(accumulate(row.begin(), row.end(), 0LL)
                   == (1LL << (&row - &tri[0])));
        for (auto& row : tri)                                             // and is a palindrome
            assert(equal(row.begin(), row.end(), row.rbegin()));
    }
    puts("pascals-triangle: ok");
}
#endif
