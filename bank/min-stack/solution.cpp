// min-stack | LC 155 | Medium | https://leetcode.com/problems/min-stack/
// Approaches: 1) stack of (value, min-so-far) pairs <- primary  2) two stacks, minima pushed only on ties/new lows
//             3) one stack of encoded deltas, O(1) extra space
// Every operation must be O(1). Scanning for the minimum on getMin() is the thing to avoid.
// val spans the full int range, so any arithmetic on values needs long long.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: each entry carries the minimum of the stack below it. All ops O(1), Space O(n). PRIMARY.
// The minimum is a property of a prefix of the stack, so it can be stored with the element that
// created that prefix. Popping restores the previous minimum for free.
class MinStack {
public:
    MinStack() {}
    void push(int val) {
        int mn = st.empty() ? val : min(val, st.back().second);
        st.emplace_back(val, mn);
    }
    void pop() { st.pop_back(); }
    int top() { return st.back().first; }
    int getMin() { return st.back().second; }
private:
    vector<pair<int, int>> st;                 // (value, min of everything at or below it)
};

// ===== Approach 2: two stacks, the minima stack only grows on a new low. All ops O(1), Space O(n) worst case.
// The `<=` matters: with `<`, pushing a duplicate minimum and popping it once loses the minimum
// that is still on the value stack.
class MinStackTwoStacks {
public:
    void push(int val) {
        st.push_back(val);
        if (mins.empty() || val <= mins.back()) mins.push_back(val);
    }
    void pop() {
        if (st.back() == mins.back()) mins.pop_back();
        st.pop_back();
    }
    int top() { return st.back(); }
    int getMin() { return mins.back(); }
private:
    vector<int> st, mins;
};

// ===== Approach 3: one stack, O(1) extra space. All ops O(1).
// On a new minimum push the encoded 2*val - oldMin instead of val. That encoded entry is strictly
// less than the new minimum, which is how pop() recognizes it and recovers oldMin = 2*min - encoded.
// long long is required: 2*val - oldMin overflows int near the bounds.
class MinStackEncoded {
public:
    void push(int val) {
        long long v = val;
        if (st.empty()) { mn = v; st.push_back(v); return; }
        if (v < mn) { st.push_back(2 * v - mn); mn = v; }
        else st.push_back(v);
    }
    void pop() {
        long long v = st.back();
        st.pop_back();
        if (v < mn) mn = 2 * mn - v;           // v was encoded, decode the previous minimum
    }
    int top() { return (int)(st.back() < mn ? mn : st.back()); }
    int getMin() { return (int)mn; }
private:
    vector<long long> st;
    long long mn = 0;
};

#ifndef LEETCODE_SUBMIT
// Replay the same call sequence against all three implementations.
template <class S>
static void replay() {
    {                                          // the sample from the problem statement
        S s;
        s.push(-2); s.push(0); s.push(-3);
        assert(s.getMin() == -3);
        s.pop();
        assert(s.top() == 0);
        assert(s.getMin() == -2);
    }
    {                                          // single element, then empty and reused
        S s;
        s.push(5);
        assert(s.top() == 5 && s.getMin() == 5);
        s.pop();
        s.push(7);
        assert(s.getMin() == 7);
    }
    {                                          // duplicate minima: pop must not drop the second one
        S s;
        s.push(1); s.push(1); s.push(2);
        assert(s.getMin() == 1);
        s.pop(); s.pop();
        assert(s.getMin() == 1);
        s.pop();
    }
    {                                          // strictly decreasing, then unwind
        S s;
        for (int v : {5, 4, 3, 2, 1}) s.push(v);
        for (int want : {1, 2, 3, 4, 5}) { assert(s.getMin() == want); s.pop(); }
    }
    {                                          // boundary values: INT_MIN/INT_MAX break naive encodings
        S s;
        s.push(INT_MAX);
        assert(s.getMin() == INT_MAX);
        s.push(INT_MIN);
        assert(s.getMin() == INT_MIN && s.top() == INT_MIN);
        s.push(0);
        assert(s.getMin() == INT_MIN && s.top() == 0);
        s.pop();
        s.pop();
        assert(s.getMin() == INT_MAX && s.top() == INT_MAX);
    }
    {                                          // 30000 calls, the stated limit, against a reference stack
        S s;
        vector<int> ref, refmin;               // refmin[i] = min of ref[0..i], the O(1) oracle
        mt19937 rng(7);
        for (int i = 0; i < 30000; ++i) {
            if (ref.empty() || rng() % 3) {
                int v = (int)(rng() % 2001) - 1000;
                s.push(v);
                refmin.push_back(ref.empty() ? v : min(v, refmin.back()));
                ref.push_back(v);
            } else {
                s.pop();
                ref.pop_back();
                refmin.pop_back();
            }
            if (!ref.empty()) {
                assert(s.top() == ref.back());
                assert(s.getMin() == refmin.back());
            }
        }
    }
}
int main() {
    replay<MinStack>();
    replay<MinStackTwoStacks>();
    replay<MinStackEncoded>();
    puts("min-stack: ok");
}
#endif
