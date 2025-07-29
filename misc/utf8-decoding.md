# UTF-8 → code points (decoding a byte string)

**Why this matters:** a `std::string` is a sequence of **bytes** (UTF-8), not characters. `s[i]` is a
byte, and one Unicode code point spans **1–4 bytes**. Any "treat each character as a unit" problem
(anagram, palindrome, dedup) over real text needs decoding first.

## The encoding
The **leading byte** announces the length; each following **continuation byte** is `10xxxxxx` and
carries 6 data bits.

| Leader pattern | Bytes | leading 1s | Data bits in leader |
|---|---|---|---|
| `0xxxxxxx` | 1 | 0 | 7 |
| `110xxxxx` | 2 | 2 | 5 |
| `1110xxxx` | 3 | 3 | 4 |
| `11110xxx` | 4 | 4 | 3 |

**Rule in one line:** the leader tells you how many data bits it holds (7/5/4/3) and how many
`10xxxxxx` bytes follow; shift-left-6 and OR each continuation byte's low 6 bits.

## Gotchas (these are the interview points)
1. **Cast bytes to `unsigned char`.** `std::string`'s `char` is often *signed*, so a byte ≥ 0x80 is
   negative → `& 0x80` and integer promotion sign-extend and corrupt the result.
2. **Test each leader with a mask:** to check `110xxxxx`, mask the top **3** bits (`c & 0xE0`) and
   compare to `0xC0`. You mask *one more* leading bit than the pattern has fixed 1s.
3. **The else-if chain is still up to 4 compares** — that's O(1), totally fine. Collapse it only if
   asked (see branchless variant).
4. **For the anagram/palindrome itself you don't need a container at all** — decode-and-count in one
   pass, skip the intermediate allocation. Materialize `u32string` only if a caller needs the sequence.

## Clean decoder (returns `std::u32string` — the purpose-built type for a string of code points)
```cpp
#include <string>
#include <cstddef>

std::u32string utf8_to_codepoints(const std::string& s) {
    std::u32string out;
    std::size_t i = 0, n = s.size();
    while (i < n) {
        unsigned char c = s[i];           // unsigned: avoid sign-extension
        char32_t cp;
        int extra;                        // # of continuation bytes to follow
        if      ((c & 0x80) == 0x00) { cp = c;        extra = 0; }  // 0xxxxxxx
        else if ((c & 0xE0) == 0xC0) { cp = c & 0x1F; extra = 1; }  // 110xxxxx
        else if ((c & 0xF0) == 0xE0) { cp = c & 0x0F; extra = 2; }  // 1110xxxx
        else if ((c & 0xF8) == 0xF0) { cp = c & 0x07; extra = 3; }  // 11110xxx
        else { ++i; continue; }           // invalid leader — skip (or throw)

        ++i;
        for (int k = 0; k < extra && i < n; ++k, ++i)
            cp = (cp << 6) | (static_cast<unsigned char>(s[i]) & 0x3F);  // 6 data bits each

        out.push_back(cp);
    }
    return out;
}
```

## Branchless leader length (C++20 `<bit>`) — only if asked "can you drop the branches?"
```cpp
unsigned char c = s[i];
int ones  = std::countl_one(c);          // # leading 1-bits == byte count (0 => ASCII => 1)
int total = ones ? ones : 1;
char32_t cp = c & (0xFF >> (ones + 1));   // leader data bits: 0x7F / 0x1F / 0x0F / 0x07
// then read (total - 1) continuation bytes with the same << 6 | (b & 0x3F)
```
Equivalent: a 256-entry lookup table `int len = table[c];`. Both trade a 4-branch chain for one op.

## Quiz yourself
- Why `unsigned char`? What breaks if you don't?
- Given a leader `0xE2`, how many bytes is the code point and how many data bits does the leader hold?
- How does the count-based anagram detect a length mismatch without a length check?
- Why is `u32string` more idiomatic than `vector<char32_t>` here, and when would you flip that choice?
