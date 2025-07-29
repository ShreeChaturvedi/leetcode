#include <string>
#include <cassert>

// PITFALL PROOF: expands only from single-char centers, so it tries only odd
// lengths. Every even-length palindrome is missed. Compiles clean, wrong on "abba".
std::string longest_palindrome(const std::string& s) {
    int n = static_cast<int>(s.size());
    int best_l = 0, best_r = 0;
    for (int c = 0; c < n; ++c) {           // BUG: only n odd centers, no gap-centers
        int l = c, r = c;
        while (l >= 0 && r < n && s[l] == s[r]) {
            --l;
            ++r;
        }
        ++l;
        --r;
        if (r - l > best_r - best_l) {
            best_l = l;
            best_r = r;
        }
    }
    return s.substr(best_l, best_r - best_l + 1);
}

int main() {
    // "abba" has no odd-length palindrome longer than 1, so this hands back one char.
    assert(longest_palindrome("abba") == "a");        // the fix (gap-centers) gives "abba"
    assert(longest_palindrome("abba").size() == 1);
    assert(longest_palindrome("babad") == "bab");     // odd answers still work
    return 0;
}
