#include <cassert>
#include <stack>
#include <string>

// one pass, push the closer we expect for each opener
// invariant: stack holds the closers still owed, top = innermost
bool is_valid(const std::string& s) {
    std::stack<char> expected;
    for (const char c : s) {
        if (c == '(') expected.push(')');
        else if (c == '[') expected.push(']');
        else if (c == '{') expected.push('}');
        else if (expected.empty() || expected.top() != c) return false;
        else expected.pop();
    }
    return expected.empty();
}

int main() {
    assert(is_valid("()") == true);
    assert(is_valid("()[]{}") == true);
    assert(is_valid("([{}])") == true);        // nested, the animation's valid run
    assert(is_valid("([)]") == false);         // interleaved, wrong order
    assert(is_valid("(]") == false);           // mismatched pair
    assert(is_valid(")") == false);            // leading closer, stack empty
    assert(is_valid("(") == false);            // unclosed opener, stack not empty at end
    assert(is_valid("") == true);              // edge: empty string, nothing owed
    return 0;
}
