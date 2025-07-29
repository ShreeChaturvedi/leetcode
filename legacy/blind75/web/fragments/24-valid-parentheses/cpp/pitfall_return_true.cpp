// PITFALL PROOF: returns true the moment the loop ends, ignoring leftover openers.
// Compiles clean, wrong result on an unclosed opener.
#include <cassert>
#include <stack>
#include <string>

bool is_valid(const std::string& s) {
    std::stack<char> expected;
    for (const char c : s) {
        if (c == '(') expected.push(')');
        else if (c == '[') expected.push(']');
        else if (c == '{') expected.push('}');
        else if (expected.empty() || expected.top() != c) return false;
        else expected.pop();
    }
    return true;   // BUG: ignores closers still owed on the stack
}

int main() {
    assert(is_valid("(") == true);        // real answer is false: ')' is still owed
    assert(is_valid("([{}])") == true);   // balanced input is unaffected
    return 0;
}
