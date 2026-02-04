// fizz-buzz | LC 412 | Easy | https://leetcode.com/problems/fizz-buzz/
// Approaches: 1) modulo per index  <- primary  2) running counters, no division
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: one pass, test divisibility by 15 first. Time O(n), Space O(n) for the output.
// PRIMARY.
//
// The only thing to get wrong is the order of the branches. `i % 3` and `i % 5` are not exclusive,
// so testing them before the combined case emits "Fizz" for 15. Either check `i % 15 == 0` first
// (equivalently `i % 3 == 0 && i % 5 == 0`, since 3 and 5 are coprime) or build the string by
// appending "Fizz" then "Buzz" and falling back to the number when nothing was appended.
//
// The answer is described as 1-indexed in the statement, but the returned vector is a plain array:
// answer[0] is the string for 1. Reserving n up front avoids the reallocation chain; n <= 10^4 so
// none of this matters for speed, it just keeps the shape honest.
class Solution {
public:
    vector<string> fizzBuzz(int n) {
        vector<string> ans;
        ans.reserve(n);
        for (int i = 1; i <= n; ++i) {
            if (i % 15 == 0) ans.push_back("FizzBuzz");
            else if (i % 3 == 0) ans.push_back("Fizz");
            else if (i % 5 == 0) ans.push_back("Buzz");
            else ans.push_back(to_string(i));
        }
        return ans;
    }
};

// ===== Approach 2: carry counters that reset at 3 and 5 instead of dividing. Time O(n),
// Space O(n). Kept because it is the standard "no modulo" interview follow-up and because it makes
// the coprimality explicit: the two counters hit zero together exactly every 15 steps.
class SolutionNoDiv {
public:
    vector<string> fizzBuzz(int n) {
        vector<string> ans;
        ans.reserve(n);
        int f = 0, b = 0;
        for (int i = 1; i <= n; ++i) {
            if (++f == 3) f = 0;
            if (++b == 5) b = 0;
            string s;
            if (f == 0) s += "Fizz";
            if (b == 0) s += "Buzz";
            if (s.empty()) s = to_string(i);
            ans.push_back(std::move(s));
        }
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // the three examples from the statement
        assert(Solution().fizzBuzz(3) == vector<string>({"1", "2", "Fizz"}));
        assert(Solution().fizzBuzz(5) == vector<string>({"1", "2", "Fizz", "4", "Buzz"}));
        assert(Solution().fizzBuzz(15) == vector<string>({"1", "2", "Fizz", "4", "Buzz", "Fizz",
                                                          "7", "8", "Fizz", "Buzz", "11", "Fizz",
                                                          "13", "14", "FizzBuzz"}));
    }
    {   // n = 1, the smallest legal input: no branch fires, the number itself comes back
        assert(Solution().fizzBuzz(1) == vector<string>({"1"}));
        assert(SolutionNoDiv().fizzBuzz(1) == vector<string>({"1"}));
    }
    {   // 15 is the input that catches branch order: a version testing 3 before 15 says "Fizz"
        auto a = Solution().fizzBuzz(15);
        assert(a[14] == "FizzBuzz");
        assert(a.back() == "FizzBuzz");
        auto b = SolutionNoDiv().fizzBuzz(30);
        assert(b[14] == "FizzBuzz" && b[29] == "FizzBuzz");
        assert(b[2] == "Fizz" && b[4] == "Buzz" && b[9] == "Buzz" && b[8] == "Fizz");
    }
    {   // the two variants agree everywhere up to the stated limit, and the counts come out right:
        // 10^4 / 3 = 3333 multiples of 3, 2000 of 5, 666 of 15
        const int n = 10000;
        auto a = Solution().fizzBuzz(n);
        auto b = SolutionNoDiv().fizzBuzz(n);
        assert(a == b);
        assert((int)a.size() == n);
        int fizz = 0, buzz = 0, fb = 0, num = 0;
        for (int i = 0; i < n; ++i) {
            if (a[i] == "FizzBuzz") ++fb;
            else if (a[i] == "Fizz") ++fizz;
            else if (a[i] == "Buzz") ++buzz;
            else { ++num; assert(a[i] == to_string(i + 1)); }
        }
        assert(fb == 666);                 // multiples of 15
        assert(fizz == 3333 - 666);        // multiples of 3 that are not multiples of 15
        assert(buzz == 2000 - 666);        // multiples of 5 that are not multiples of 15
        assert(num == n - 3333 - 2000 + 666);
        assert(a[n - 1] == "Buzz");        // 10^4 is divisible by 5 but not by 3
        assert(a[n - 2] == "Fizz");        // 9999 = 3 * 3333, and not a multiple of 5
    }
    {   // per-index oracle straight from the four rules in the statement
        for (int n : {1, 2, 7, 16, 45, 101}) {
            auto a = Solution().fizzBuzz(n);
            assert((int)a.size() == n);
            for (int i = 1; i <= n; ++i) {
                string want = (i % 3 == 0 ? "Fizz" : "") + string(i % 5 == 0 ? "Buzz" : "");
                if (want.empty()) want = to_string(i);
                assert(a[i - 1] == want);
            }
        }
    }

    puts("fizz-buzz: ok");
}
#endif
