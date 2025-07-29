// PITFALL PROOF: encode skips empty strings. Compiles clean, but the empties
// vanish after a round trip. decode itself is correct.
#include <cassert>
#include <cstddef>
#include <string>
#include <vector>

// BUG: continue on empty, so no 0# is emitted for it
std::string encode(const std::vector<std::string>& strs) {
    std::string out;
    for (const std::string& s : strs) {
        if (s.empty()) {
            continue;                  // skip, nothing to store
        }
        out += std::to_string(s.size());
        out += '#';
        out += s;
    }
    return out;
}

std::vector<std::string> decode(const std::string& s) {
    std::vector<std::string> out;
    std::size_t i = 0;
    while (i < s.size()) {
        std::size_t len = 0;
        while (s[i] != '#') {
            len = len * 10 + (s[i] - '0');
            ++i;
        }
        ++i;
        out.push_back(s.substr(i, len));
        i += len;
    }
    return out;
}

int main() {
    const std::vector<std::string> in = {"a", "", ""};
    // the two empties never emit 0#, so they are gone after a round trip
    const std::vector<std::string> got = decode(encode(in));
    assert((got == std::vector<std::string>{"a"}));
    assert(got.size() == 1);
    return 0;
}
