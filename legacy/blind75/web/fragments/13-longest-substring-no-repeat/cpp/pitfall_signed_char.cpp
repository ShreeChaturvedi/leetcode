// PITFALL PROOF: indexing the last-seen table with a plain (signed) char.
// For any byte over 127 a signed char is negative, so last[c] would read before the
// array. This proof shows the negative index deterministically; it never performs the
// out-of-bounds access itself (that would be undefined behavior). char is signed here.
#include <string>
#include <cassert>

int main() {
    std::string str = "caf\xe9";               // last byte 0xe9 = 233, a non-ASCII byte
    char signed_index = str[3];                // BUG: plain char, signed on this platform
    assert(static_cast<int>(signed_index) < 0);           // negative -> last[signed_index] is out of range
    unsigned char safe_index = str[3];         // FIX: read through unsigned char
    assert(static_cast<int>(safe_index) == 233);          // 0..255, a valid table index
    return 0;
}
