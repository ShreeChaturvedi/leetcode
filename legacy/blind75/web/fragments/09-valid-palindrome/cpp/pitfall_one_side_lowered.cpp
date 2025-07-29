// PITFALL PROOF: lowers only cr and compares it against a raw cl.
// Compiles clean, wrong result. The bug is purely logical, not UB.
#include <cassert>
#include <cctype>
#include <cstddef>
#include <string>

// BUG: only cr is lowered, cl is compared as-is
bool is_palindrome(const std::string& s) {
    std::size_t l = 0, r = s.length() - 1;
    while (l < r) {
        unsigned char cl = s[l], cr = s[r];
        if (!std::isalnum(cl))      ++l;
        else if (!std::isalnum(cr)) --r;
        else if (cl != std::tolower(cr)) return false;   // only cr lowered
        else { ++l; --r; }
    }
    return true;
}

int main() {
    // "Aa" is a palindrome ignoring case, but 'A' (65) != tolower('a') = 'a' (97)
    assert(is_palindrome("Aa") == false);   // WRONG, the correct answer is true
    // an all-lowercase input still passes, so the bug hides in easy tests
    assert(is_palindrome("aba") == true);
    return 0;
}
