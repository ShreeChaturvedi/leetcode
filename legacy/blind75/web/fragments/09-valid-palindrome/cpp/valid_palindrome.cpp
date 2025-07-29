#include <cassert>
#include <cctype>
#include <cstddef>
#include <string>

// two pointers walk inward, skip non-alphanumeric, compare lowered
// cast to unsigned char first: a negative char is UB in isalnum / tolower
bool is_palindrome(const std::string& s) {
    std::size_t l = 0, r = s.length() - 1;   // s is non-empty by constraint
    while (l < r) {
        unsigned char cl = s[l], cr = s[r];
        if (!std::isalnum(cl))      ++l;             // skip left junk
        else if (!std::isalnum(cr)) --r;             // skip right junk
        else if (std::tolower(cl) != std::tolower(cr)) return false;
        else { ++l; --r; }                           // matched, step both
    }
    return true;
}

int main() {
    assert(is_palindrome("A man, a plan, a canal: Panama") == true);   // example 1
    assert(is_palindrome("race a car") == false);                      // example 2
    assert(is_palindrome(" ") == true);                                // empty after cleaning
    assert(is_palindrome("Aa") == true);                               // case-insensitive
    assert(is_palindrome("0P") == false);                              // '0' vs 'P'
    assert(is_palindrome(".,") == true);                               // all punctuation, l crosses r
    assert(is_palindrome("a.") == true);                               // trailing junk skipped
    assert(is_palindrome("ab") == false);                              // shortest real mismatch
    return 0;
}
