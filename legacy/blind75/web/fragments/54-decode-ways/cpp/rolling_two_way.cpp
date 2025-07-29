#include <cassert>
#include <string>
#include <cstddef>

// ways(i) counts decodings of the first i digits, two rolling ints
int num_decodings(const std::string& s) {
    if (s.empty()) return 0;
    int prev2 = 1;                          // empty prefix, the seed that makes it work
    int prev1 = (s[0] != '0') ? 1 : 0;      // first digit, 0 ways if it is '0'
    for (std::size_t i = 1; i < s.size(); ++i) {
        int cur = 0;
        if (s[i] != '0') cur += prev1;              // s[i] alone as 1..9
        int two = (s[i - 1] - '0') * 10 + (s[i] - '0');
        if (two >= 10 && two <= 26) cur += prev2;   // s[i-1..i] as 10..26
        prev2 = prev1;                              // slide the pair forward
        prev1 = cur;
    }
    return prev1;                                   // ways for the whole string
}

int main() {
    assert(num_decodings("226") == 3);     // 2 26, 22 6, 2 2 6
    assert(num_decodings("12") == 2);      // 1 2, 12
    assert(num_decodings("06") == 0);      // leading zero, dead
    assert(num_decodings("0") == 0);       // lone zero
    assert(num_decodings("10") == 1);      // zero absorbed into 10
    assert(num_decodings("27") == 1);      // 27 out of range, only 2 7
    assert(num_decodings("100") == 0);     // trailing 00 kills it
    assert(num_decodings("1226") == 5);
    assert(num_decodings("2101") == 1);    // 2 10 1 only
    assert(num_decodings("") == 0);        // edge: empty string
    return 0;
}
