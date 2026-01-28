// nested-list-weight-sum | LC 339 | Medium | PREMIUM | https://leetcode.com/problems/nested-list-weight-sum/
// Approaches: 1) DFS carrying the depth  <- primary  2) BFS, one level per round
//
// LeetCode supplies the NestedInteger class; the editor only ever sees `class Solution`. To make
// this file compile and run standalone, a minimal NestedInteger with the exact same public
// interface is defined below under `#ifndef LEETCODE_SUBMIT`, together with a parser that builds
// one from a literal like "[[1,1],2,[1,1]]" for the tests. Paste only `class Solution`.
//
// The weight here is the depth counting downward (outermost list = depth 1), so a plain DFS that
// passes depth + 1 into each sublist is enough. LC 364 (Nested List Weight Sum II) inverts the
// weight and is the problem where the BFS "add the running prefix once per level" trick is
// actually needed; keeping BFS here makes that contrast visible.
#include <bits/stdc++.h>
using namespace std;

#ifndef LEETCODE_SUBMIT
// ===== Local stand-in for LeetCode's NestedInteger. Not part of the submission.
class NestedInteger {
public:
    NestedInteger() : integer(0), holdsInt(false) {}
    NestedInteger(int value) : integer(value), holdsInt(true) {}
    bool isInteger() const { return holdsInt; }
    int getInteger() const { return integer; }
    void setInteger(int value) { integer = value; holdsInt = true; list.clear(); }
    void add(const NestedInteger& ni) { holdsInt = false; list.push_back(ni); }
    const vector<NestedInteger>& getList() const { return list; }

private:
    int integer;
    bool holdsInt;
    vector<NestedInteger> list;
};
#endif

// ===== Approach 1: DFS, depth passed down. Time O(total elements), Space O(max depth). PRIMARY.
class Solution {
public:
    int depthSum(vector<NestedInteger>& nestedList) {
        return sum(nestedList, 1);
    }

private:
    int sum(const vector<NestedInteger>& list, int depth) {
        int total = 0;
        for (const NestedInteger& ni : list) {
            if (ni.isInteger()) total += ni.getInteger() * depth;
            else total += sum(ni.getList(), depth + 1);
        }
        return total;
    }
};

// ===== Approach 2: BFS level by level. Time O(total elements), Space O(widest level).
// Avoids recursion, which matters when the stated max depth (50) is instead unbounded.
class SolutionBFS {
public:
    int depthSum(vector<NestedInteger>& nestedList) {
        int total = 0, depth = 1;
        vector<const NestedInteger*> level;
        for (const NestedInteger& ni : nestedList) level.push_back(&ni);
        while (!level.empty()) {
            vector<const NestedInteger*> next;
            for (const NestedInteger* ni : level) {
                if (ni->isInteger()) total += ni->getInteger() * depth;
                else for (const NestedInteger& child : ni->getList()) next.push_back(&child);
            }
            level.swap(next);
            ++depth;
        }
        return total;
    }
};

#ifndef LEETCODE_SUBMIT
// Parse "[[1,1],2,[1,1]]" into the top-level vector<NestedInteger>.
static vector<NestedInteger> parseList(const string& s, size_t& i);

static NestedInteger parseItem(const string& s, size_t& i) {
    if (s[i] == '[') {
        NestedInteger ni;  // default-constructed == empty nested list
        for (const NestedInteger& k : parseList(s, i)) ni.add(k);
        return ni;
    }
    int sign = 1;
    if (s[i] == '-') { sign = -1; ++i; }
    int v = 0;
    while (i < s.size() && isdigit((unsigned char)s[i])) v = v * 10 + (s[i++] - '0');
    return NestedInteger(sign * v);
}

static vector<NestedInteger> parseList(const string& s, size_t& i) {
    vector<NestedInteger> out;
    ++i;  // consume '['
    while (i < s.size() && s[i] != ']') {
        if (s[i] == ',') { ++i; continue; }
        out.push_back(parseItem(s, i));
    }
    ++i;  // consume ']'
    return out;
}

static vector<NestedInteger> parse(const string& s) {
    size_t i = 0;
    return parseList(s, i);
}

int main() {
    auto both = [](const string& literal) {
        auto a = parse(literal), b = parse(literal);
        int x = Solution().depthSum(a);
        int y = SolutionBFS().depthSum(b);
        assert(x == y);
        return x;
    };

    // the three samples
    assert(both("[[1,1],2,[1,1]]") == 10);
    assert(both("[1,[4,[6]]]") == 27);
    assert(both("[0]") == 0);

    // the statement's own illustration: [1,[2,2],[[3],2],1], each value equal to its depth
    assert(both("[1,[2,2],[[3],2],1]") == 1 * 1 + 2 * 2 * 2 + 3 * 3 + 2 * 2 + 1 * 1);

    // empty sublists contribute nothing and must not be treated as integers
    assert(both("[[],[[]],1]") == 1);
    assert(both("[[[[]]]]") == 0);

    // negatives at depth, from the stated value range [-100, 100]
    assert(both("[-100,[-100,[100]]]") == -100 + -200 + 300);
    assert(both("[[-1,-2],[-3]]") == -12);

    // maximum stated depth of 50, at the extreme value: 100 * 50
    {
        string s(50, '[');
        s += "100";
        s += string(50, ']');
        assert(both(s) == 100 * 50);
    }

    // top-level breadth at the stated limit of 50
    {
        string s = "[";
        for (int i = 0; i < 50; ++i) s += (i ? ",1" : "1");
        s += "]";
        assert(both(s) == 50);
    }

    puts("nested-list-weight-sum: ok");
}
#endif
