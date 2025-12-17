// permutation-sequence | LC 60 | Hard | https://leetcode.com/problems/permutation-sequence/
// Approaches: 1) factorial number system, pick each digit directly. O(n^2) time, O(n) space <- primary
//             2) next_permutation k-1 times, O(k * n) = up to 362880 * 9. Kept to show why it loses.
// Do not enumerate. The permutations of a fixed suffix set are grouped by their first element, and
// each group has (n-1)! members, so with k made 0-based the first element is the (k / (n-1)!)-th
// smallest unused value and the rest of the problem is the same question on k % (n-1)!. That is
// exactly writing k in the factorial base: k = c1*(n-1)! + c2*(n-2)! + ... The digits c_i are the
// Lehmer code of the answer. n <= 9 so 9! = 362880 fits in an int, and the whole thing is n steps
// of "remove the c-th remaining value", which is O(n^2) with a vector and O(n log n) with a BIT.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: factorial number system / Lehmer code. Time O(n^2), Space O(n). PRIMARY.
class Solution {
public:
    string getPermutation(int n, int k) {
        int fact[10];
        fact[0] = 1;
        for (int i = 1; i <= 9; ++i) fact[i] = fact[i - 1] * i;  // 9! = 362880, fits an int

        vector<char> pool;
        for (int d = 1; d <= n; ++d) pool.push_back(char('0' + d));

        --k;  // 0-based rank
        string out;
        for (int i = n; i >= 1; --i) {
            int block = fact[i - 1];      // permutations sharing the same next character
            int idx = k / block;          // 0 <= idx < i because k < i!
            k %= block;
            out += pool[idx];
            pool.erase(pool.begin() + idx);
        }
        return out;
    }
};

// ===== Approach 2: advance next_permutation k-1 times. Time O(k*n), Space O(n).
// For n = 9, k = 362880 this walks every permutation: correct, but 3.3M character moves for an
// answer that is 9 divisions away. Kept as the reference the fast version is checked against.
class SolutionNextPerm {
public:
    string getPermutation(int n, int k) {
        string s;
        for (int d = 1; d <= n; ++d) s += char('0' + d);
        for (int i = 1; i < k; ++i) next_permutation(s.begin(), s.end());
        return s;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {  // samples
        assert(Solution().getPermutation(3, 3) == "213");
        assert(Solution().getPermutation(4, 9) == "2314");
        assert(Solution().getPermutation(3, 1) == "123");
    }
    {  // n = 1: the only permutation
        assert(Solution().getPermutation(1, 1) == "1");
    }
    {  // k at both ends for every n: first is sorted, last is reversed
        for (int n = 1; n <= 9; ++n) {
            int f = 1;
            for (int i = 2; i <= n; ++i) f *= i;
            string first, last;
            for (int d = 1; d <= n; ++d) first += char('0' + d);
            last = first;
            reverse(last.begin(), last.end());
            assert(Solution().getPermutation(n, 1) == first);
            assert(Solution().getPermutation(n, f) == last);
        }
    }
    {  // exhaustive against next_permutation for n <= 7 (5040 permutations at n = 7)
        for (int n = 1; n <= 7; ++n) {
            string s;
            for (int d = 1; d <= n; ++d) s += char('0' + d);
            int k = 1;
            do {
                assert(Solution().getPermutation(n, k) == s);
                ++k;
            } while (next_permutation(s.begin(), s.end()));
        }
    }
    {  // n = 9 at the extreme k, where enumeration would be 362880 steps. Cross-checked once.
        assert(Solution().getPermutation(9, 362880) == "987654321");
        assert(Solution().getPermutation(9, 1) == "123456789");
        assert(Solution().getPermutation(9, 362880) == SolutionNextPerm().getPermutation(9, 362880));
        // a middle k: 8! = 40320, so k = 40321 is the first permutation starting with 2
        assert(Solution().getPermutation(9, 40321) == "213456789");
        assert(Solution().getPermutation(9, 40320) == "198765432");
    }
    puts("permutation-sequence: ok");
}
#endif
