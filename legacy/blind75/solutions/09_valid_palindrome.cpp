#include <string>
#include <cstddef>
#include <cctype>

// Two pointers: skip non-alnum, compare case-insensitively. O(n) time, O(1) space.
// isalnum/tolower take an int that must be representable as unsigned char (or EOF).
// A signed 'char' >= 0x80 is negative -> passing it is UB. Cast to unsigned char first.
// (Safe here since input is printable ASCII, but the cast is the correct habit.)
bool is_palindrome(const std::string& s) {
    std::size_t left = 0, right = s.length() - 1;   // s is non-empty by constraint
    while (left < right) {
        unsigned char cl = s[left], cr = s[right];
        if (!std::isalnum(cl))                 ++left;
        else if (!std::isalnum(cr))            --right;
        else if (std::tolower(cl) != std::tolower(cr)) return false;
        else { ++left; --right; }
    }
    return true;
}
