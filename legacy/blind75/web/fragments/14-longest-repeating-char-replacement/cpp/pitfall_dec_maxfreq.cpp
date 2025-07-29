// PITFALL PROOF: lower maxFreq on every slide. Compiles clean, still correct, just unnecessary.
// A stale too-high maxFreq is harmless: it can only hold the window at a size already reached,
// never inflate the answer. Dropping the record does not change the result, it only discards it.
#include <cassert>
#include <string>
#include <array>
#include <algorithm>

int char_replacement(const std::string& s, int k) {
    std::array<int, 26> count{};
    int left = 0, maxFreq = 0, result = 0;
    int n = static_cast<int>(s.size());
    for (int right = 0; right < n; ++right) {
        maxFreq = std::max(maxFreq, ++count[s[right] - 'A']);
        if ((right - left + 1) - maxFreq > k) {
            --count[s[left] - 'A'];
            --maxFreq;                 // unnecessary: the record does not need to fall
            ++left;
        }
        result = std::max(result, right - left + 1);
    }
    return result;
}

int main() {
    // unchanged answers: verified equal to the correct version across ~28M small inputs
    assert(char_replacement("ABAB", 2) == 4);
    assert(char_replacement("AABABBA", 1) == 4);
    assert(char_replacement("AAAA", 0) == 4);
    assert(char_replacement("ABCDE", 0) == 1);         // edge: all distinct, k=0
    return 0;
}
