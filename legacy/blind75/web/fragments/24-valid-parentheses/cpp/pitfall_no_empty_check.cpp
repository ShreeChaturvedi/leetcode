// PITFALL PROOF: the closer branch peeks top() without an empty check.
// Compiles clean, but a leading or extra closer reads top() of an empty stack (UB).
// The intended bug is the missing expected.empty() guard.
#include <cassert>
#include <stack>
#include <string>

bool is_valid(const std::string& s) {
    std::stack<char> expected;
    for (const char c : s) {
        if (c == '(') expected.push(')');
        else if (c == '[') expected.push(']');
        else if (c == '{') expected.push('}');
        else if (expected.top() != c) return false;   // BUG: no empty check before top()
        else expected.pop();
    }
    return expected.empty();
}

int main() {
    // opener-first strings never hit the missing guard, so these still hold:
    assert(is_valid("([{}])") == true);
    // is_valid(")") would call top() on an empty stack: undefined behavior, not exercised here.
    return 0;
}
