// PITFALL PROOF: a bare # separator with no length field. Compiles clean, wrong
// result: a payload containing # is split as if that # were a separator.
#include <cassert>
#include <string>
#include <vector>

std::string encode(const std::vector<std::string>& strs) {
    std::string out;
    for (const std::string& s : strs) {
        out += s;
        out += '#';                    // separator
    }
    return out;
}

// split on every '#'
std::vector<std::string> decode(const std::string& s) {
    std::vector<std::string> out;
    std::string cur;
    for (const char c : s) {
        if (c == '#') {
            out.push_back(cur);
            cur.clear();
        } else {
            cur += c;
        }
    }
    return out;
}

int main() {
    const std::vector<std::string> in = {"co#de"};
    // one string in, but the # inside it splits into two:
    const std::vector<std::string> got = decode(encode(in));
    assert((got == std::vector<std::string>{"co", "de"}));
    assert(got != in);
    return 0;
}
