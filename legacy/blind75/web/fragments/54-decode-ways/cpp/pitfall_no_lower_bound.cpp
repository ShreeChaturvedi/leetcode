// PITFALL PROOF: tests two <= 26 without the >= 10 guard. Compiles clean, overcounts.
// A leading-zero pair like "06" or "00" slips through as a valid two-digit code.
#include <cassert>
#include <string>
#include <cstddef>

int num_decodings(const std::string& s) {
    if (s.empty()) return 0;
    int prev2 = 1;
    int prev1 = (s[0] != '0') ? 1 : 0;
    for (std::size_t i = 1; i < s.size(); ++i) {
        int cur = 0;
        if (s[i] != '0') cur += prev1;
        int two = (s[i - 1] - '0') * 10 + (s[i] - '0');
        if (two <= 26) cur += prev2;                // BUG: accepts 00..09 as codes
        prev2 = prev1;
        prev1 = cur;
    }
    return prev1;
}

int main() {
    assert(num_decodings("06") == 1);      // correct is 0, "06" is not a code
    assert(num_decodings("100") == 1);     // correct is 0
    return 0;
}
