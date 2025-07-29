// PITFALL PROOF: validity check flipped to maxFreq - windowLen. Compiles clean, wrong result.
// windowLen - maxFreq is the count of letters to replace, always >= 0. Flipped it is <= 0, never
// exceeds k, so the window never slides and grows to the whole string, returning n.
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
        if (maxFreq - (right - left + 1) > k) {        // BUG: subtraction order flipped
            --count[s[left] - 'A'];
            ++left;
        }
        result = std::max(result, right - left + 1);
    }
    return result;
}

int main() {
    // never slides: returns the full length instead of the true answer
    assert(char_replacement("AABABBA", 1) == 7);       // wrong; correct answer is 4
    assert(char_replacement("AAAB", 0) == 4);          // wrong; correct answer is 3
    return 0;
}
