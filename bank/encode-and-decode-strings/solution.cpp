// encode-and-decode-strings | LC 271 | Medium | https://leetcode.com/problems/encode-and-decode-strings/
// PREMIUM: statement reconstructed from mirrors (doocs/leetcode, leetcode.ca) and the NeetCode twin
// "string-encode-and-decode", which puts both methods on `class Solution` instead of `class Codec`.
//   encode(vector<string>) -> string, sent over a wire, decode(string) -> the original list.
//   1 <= strs.length <= 200, 0 <= strs[i].length <= 200, and strs[i] may contain ANY of the 256
//   ASCII bytes. No eval/serialization libraries, no state carried between the two calls.
// Approaches: 1) length-prefix "<len>#<payload>"  <- primary   2) fixed 4-byte binary length header
// C++ only: std::string is a byte container so it round-trips '\0' fine; the same code in a language
// with NUL-terminated strings would need approach 2's explicit byte handling anyway.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: length prefix, "<decimal len>#<payload>". Time O(total), Space O(total). PRIMARY.
// The whole point of the problem is that NO byte is safe as a separator: the payload can contain
// '#', ',', '\n', even '\0'. So do not search for a delimiter. Read a length, then take exactly
// that many bytes by count. The '#' only terminates the length FIELD, where digits are the only
// legal characters, so it is unambiguous there.
// [] encodes to "" and "" decodes to [], which is the round trip that catches off-by-one bugs.
class Codec {
public:
    // Encodes a list of strings to a single string.
    string encode(vector<string>& strs) {
        string out;
        for (const string& s : strs) {
            out += to_string(s.size());
            out += '#';
            out += s;
        }
        return out;
    }

    // Decodes a single string to a list of strings.
    vector<string> decode(string s) {
        vector<string> out;
        size_t i = 0;
        while (i < s.size()) {
            size_t j = s.find('#', i);              // first '#' after i ends the length field
            size_t len = (size_t)stoul(s.substr(i, j - i));
            out.push_back(s.substr(j + 1, len));    // exact count, so any byte is safe in here
            i = j + 1 + len;
        }
        return out;
    }
};

// ===== Approach 2: fixed 4-byte big-endian length header. Same complexity, no parsing at all.
// What a real wire protocol does. The header is constant width, so decode does arithmetic instead
// of scanning for '#'. Costs 4 bytes per string instead of 1-4, and cannot be read by a human,
// but there is no delimiter anywhere and no numeric parse to get wrong.
class CodecBinary {
public:
    string encode(vector<string>& strs) {
        string out;
        for (const string& s : strs) {
            unsigned n = (unsigned)s.size();
            for (int shift = 24; shift >= 0; shift -= 8)
                out += (char)((n >> shift) & 0xFF);
            out += s;
        }
        return out;
    }

    vector<string> decode(string s) {
        vector<string> out;
        size_t i = 0;
        while (i + 4 <= s.size()) {
            unsigned n = 0;
            for (int k = 0; k < 4; ++k)
                n = (n << 8) | (unsigned char)s[i + k];   // cast: char may be signed
            i += 4;
            out.push_back(s.substr(i, n));
            i += n;
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
// The encoded form is unspecified, so only the round trip is testable. Assert both directions
// on a fresh object each time (the problem forbids carrying state between encode and decode).
static void roundTrip(vector<string> strs) {
    { Codec enc, dec; assert(dec.decode(enc.encode(strs)) == strs); }
    { CodecBinary enc, dec; assert(dec.decode(enc.encode(strs)) == strs); }
}
int main() {
    roundTrip({"Hello", "World"});                       // sample 1
    roundTrip({""});                                     // sample 2: one empty string, NOT []
    roundTrip({});                                       // empty list -> "" -> empty list
    roundTrip({"", "", ""});                             // several empties: lengths carry all the info
    roundTrip({"a"});                                    // single character
    roundTrip({"#", "##", "3#3"});                       // '#' inside the payload
    roundTrip({"4#abc"});                                // payload that LOOKS like a header
    roundTrip({"12", "34"});                             // payload that is all digits
    roundTrip({"a,b", "c:d", "a\nb", "a b"});            // every other tempting delimiter
    roundTrip({string("a\0b", 3), string(1, '\0')});     // embedded NUL bytes
    {                                                    // all 256 byte values in one payload
        string all;
        for (int b = 0; b < 256; ++b) all += (char)b;
        roundTrip({all, "after"});
    }
    {                                                    // the stated limits: 200 strings x 200 bytes
        vector<string> big;
        for (int i = 0; i < 200; ++i) big.push_back(string(200, (char)(i % 256)));
        roundTrip(big);
    }
    {                                                    // a length that is 3 decimal digits, so the
        vector<string> v{string(200, 'x'), "y"};         // header width varies between entries
        Codec c1, c2;
        string e = c1.encode(v);
        assert(e.substr(0, 4) == "200#");
        assert(c2.decode(e) == v);
    }
    puts("encode-and-decode-strings: ok");
}
#endif
