#include <string>
#include <cassert>

// PITFALL PROOF: reads the window straight off the loop. The while stops one step
// after the ends stop matching, so l and r have each overshot by one. The true
// length is r - l - 1, not r - l + 1. Compiles clean, off by two.
int palindrome_len(const std::string& s, int c) {
    int n = static_cast<int>(s.size());
    int l = c, r = c;
    while (l >= 0 && r < n && s[l] == s[r]) {
        --l;
        ++r;
    }
    return r - l + 1;                        // BUG: overshot, true length is r - l - 1
}

int main() {
    // "aba" centered at index 1 expands to l = -1, r = 3, so r - l + 1 = 5,
    // but the palindrome "aba" is length 3 = r - l - 1.
    assert(palindrome_len("aba", 1) == 5);   // reports 5, off by two
    assert(palindrome_len("aba", 1) != 3);   // the correct length it should report
    return 0;
}
