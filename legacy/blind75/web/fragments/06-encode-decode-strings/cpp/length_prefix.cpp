#include <cassert>
#include <cstddef>
#include <string>
#include <vector>

// len#payload per string. decode reads exactly len bytes, so any byte is safe.
std::string encode(const std::vector<std::string>& strs) {
    std::string out;
    for (const std::string& s : strs) {
        out += std::to_string(s.size());   // length header
        out += '#';                         // end of header
        out += s;                           // raw payload
    }
    return out;                             // [] -> ""
}

std::vector<std::string> decode(const std::string& s) {
    std::vector<std::string> out;
    std::size_t i = 0;
    while (i < s.size()) {
        std::size_t len = 0;
        while (s[i] != '#') {               // read digits to the #
            len = len * 10 + (s[i] - '0');
            ++i;
        }
        ++i;                                // step past the #
        out.push_back(s.substr(i, len));    // slice exactly len bytes
        i += len;                           // jump over the payload
    }
    return out;                             // "" -> []
}

int main() {
    const std::vector<std::string> a = {"neet", "co#de", ""};
    assert(encode(a) == "4#neet5#co#de0#");
    assert(decode(encode(a)) == a);

    const std::vector<std::string> single_empty = {""};
    assert(encode(single_empty) == "0#");
    assert(decode(encode(single_empty)) == single_empty);

    const std::vector<std::string> empty_list = {};
    assert(encode(empty_list).empty());
    assert(decode("").empty());

    // adversarial: payloads full of digits, #, and header look-alikes
    const std::vector<std::string> tricky = {"", "###", "5#not-a-header", "12", "\n\t "};
    assert(decode(encode(tricky)) == tricky);

    return 0;
}
