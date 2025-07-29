// PITFALL PROOF: reads the length correctly but slices starting on the '#'
// instead of one byte past it. Compiles clean, every decoded string is shifted.
#include <cassert>
#include <cstddef>
#include <string>
#include <vector>

std::string encode(const std::vector<std::string>& strs) {
    std::string out;
    for (const std::string& s : strs) {
        out += std::to_string(s.size());
        out += '#';
        out += s;
    }
    return out;
}

// BUG: no ++i before substr, so i still sits on the '#'
std::vector<std::string> decode(const std::string& s) {
    std::vector<std::string> out;
    std::size_t i = 0;
    while (i < s.size()) {
        std::size_t len = 0;
        while (s[i] != '#') {
            len = len * 10 + (s[i] - '0');
            ++i;
        }
        out.push_back(s.substr(i, len));   // i still on the '#'
        i += len + 1;
    }
    return out;
}

int main() {
    const std::vector<std::string> in = {"neet"};
    // slice starts at the '#': takes "#nee", dropping the final 't'
    const std::vector<std::string> got = decode(encode(in));
    assert((got == std::vector<std::string>{"#nee"}));
    return 0;
}
