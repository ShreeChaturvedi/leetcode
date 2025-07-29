#include <string>
#include <cstddef>
#include <vector>

// <len>#<payload> per string. Decoding reads by EXACT count, so any byte (incl. '#', digits)
// may appear in the payload — the '#' only terminates the length field, it's not a "safe" delimiter.

std::string encode(const std::vector<std::string>& strs) {
    std::string result;
    for (const std::string& str : strs) {
        result += std::to_string(str.size());
        result += '#';
        result += str;
    }
    return result;                       // empty list -> "" (loop runs zero times)
}

// Parse the decimal length at pos; advance pos through the digits AND past the '#',
// leaving pos on the first payload byte.
void decode_helper(const std::string& base_str, std::size_t& pos, std::size_t& next_len) {
    next_len = 0;
    while (pos < base_str.size() && base_str[pos] != '#') {
        next_len = next_len * 10 + (base_str[pos] - '0');
        ++pos;
    }
    ++pos;                               // skip the '#'
}

std::vector<std::string> decode(const std::string& strs) {
    std::vector<std::string> vec;
    std::size_t pos = 0, next_len = 0;
    while (pos < strs.size()) {
        decode_helper(strs, pos, next_len);
        vec.push_back(strs.substr(pos, next_len));   // pos already at payload
        pos += next_len;                             // no +1: helper already skipped '#'
    }
    return vec;                          // "" -> [] (loop runs zero times)
}
