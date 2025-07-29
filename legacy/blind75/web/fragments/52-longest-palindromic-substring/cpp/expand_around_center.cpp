#include <string>
#include <cassert>

// Try every one of the 2n-1 centers (n char-centers, n-1 gap-centers). Push l, r
// outward while the ends match. The while overshoots by one, so the palindrome is
// [l + 1, r - 1]. Keep the widest window seen. O(n^2) time, O(1) extra space.
std::string longest_palindrome(const std::string& s) {
    int n = static_cast<int>(s.size());
    int best_l = 0, best_r = 0;             // widest window so far, inclusive
    for (int c = 0; c < 2 * n - 1; ++c) {
        int l = c / 2;
        int r = l + (c & 1);                // c odd: l, r straddle a gap
        while (l >= 0 && r < n && s[l] == s[r]) {
            --l;
            ++r;
        }
        ++l;                                // undo the overshoot
        --r;                                // palindrome is now [l, r]
        if (r - l > best_r - best_l) {
            best_l = l;
            best_r = r;
        }
    }
    return s.substr(best_l, best_r - best_l + 1);
}

int main() {
    assert(longest_palindrome("babad") == "bab");   // first length-3 window wins
    assert(longest_palindrome("cbbd") == "bb");      // even palindrome via a gap-center
    assert(longest_palindrome("abba") == "abba");    // even center spans all four
    assert(longest_palindrome("a") == "a");          // single character
    assert(longest_palindrome("ac") == "a");         // no expansion, keep the first char
    assert(longest_palindrome("") == "");            // edge: empty input
    return 0;
}
