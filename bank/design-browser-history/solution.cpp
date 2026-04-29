// design-browser-history | LC 1472 | Medium | https://leetcode.com/problems/design-browser-history/
// Approaches: 1) one vector + cursor + logical end, O(1) per op  <- primary
//             2) the hint's two stacks (back / forward), O(steps) per move
// The state is a single line of pages with a cursor on it. back and forward move the cursor and
// clamp; visit writes at cursor+1 and discards everything after it.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: array with a cursor and a logical end. visit / back / forward all O(1)
// (visit is amortized O(1) because the vector only ever grows). Space O(total visits). PRIMARY.
// `end_` is what makes visit O(1): clearing the forward history is just moving the logical end
// down to cur+1, never an erase. The stale entries past end_ are unreachable and get overwritten
// by the next visit.
// Clamping is the whole of back and forward. `steps` can be up to 100 while the history may be
// shorter, so back(7) from index 1 lands on 0, not on -1. The statement's own trace ends with
// exactly that call.
class BrowserHistory {
public:
    BrowserHistory(string homepage) : pages{move(homepage)}, cur(0), end_(1) {}

    void visit(string url) {
        ++cur;
        if (cur < (int)pages.size()) pages[cur] = move(url);   // reuse the slot, forward history dies
        else pages.push_back(move(url));
        end_ = cur + 1;                                        // everything beyond cur is gone
    }

    string back(int steps) {
        cur = max(0, cur - steps);
        return pages[cur];
    }

    string forward(int steps) {
        cur = min(end_ - 1, cur + steps);
        return pages[cur];
    }

private:
    vector<string> pages;
    int cur;     // index of the page currently displayed
    int end_;    // one past the last live page; pages[end_..] is dead forward history
};

// ===== Approach 2: two stacks, the shape the problem's first hint describes. Space O(visits).
// back(k) / forward(k) are O(k) because each step physically moves one string from one stack to
// the other, and with steps <= 100 and 5000 calls that is 500k moves worst case: fine for the
// judge, but strictly worse than the cursor. visit is O(1) amortized only because clearing the
// forward history is a clear() of a stack rather than an erase from the middle.
// Kept for the derivation: the two stacks are literally the two halves of approach 1's array,
// split at the cursor, and seeing that is what motivates collapsing them into one array.
class BrowserHistoryStacks {
public:
    BrowserHistoryStacks(string homepage) : current(move(homepage)) {}

    void visit(string url) {
        backward.push_back(move(current));
        current = move(url);
        forwardStack.clear();                    // a new visit kills the forward history
    }

    string back(int steps) {
        while (steps-- > 0 && !backward.empty()) {
            forwardStack.push_back(move(current));
            current = move(backward.back());
            backward.pop_back();
        }
        return current;
    }

    string forward(int steps) {
        while (steps-- > 0 && !forwardStack.empty()) {
            backward.push_back(move(current));
            current = move(forwardStack.back());
            forwardStack.pop_back();
        }
        return current;
    }

private:
    vector<string> backward, forwardStack;
    string current;
};

#ifndef LEETCODE_SUBMIT
// Replay the exact call sequence from the statement against both implementations.
template <class T>
static void replay() {
    T h("leetcode.com");
    h.visit("google.com");
    h.visit("facebook.com");
    h.visit("youtube.com");
    assert(h.back(1) == "facebook.com");
    assert(h.back(1) == "google.com");
    assert(h.forward(1) == "facebook.com");
    h.visit("linkedin.com");                  // clears the forward history (youtube.com is gone)
    assert(h.forward(2) == "linkedin.com");   // nothing ahead, so the cursor does not move
    assert(h.back(2) == "google.com");
    assert(h.back(7) == "leetcode.com");      // clamps at the homepage
}
int main() {
    replay<BrowserHistory>();
    replay<BrowserHistoryStacks>();

    {   // fresh object: back and forward are both no-ops on the homepage alone
        BrowserHistory h("a.com");
        assert(h.back(100) == "a.com");
        assert(h.forward(100) == "a.com");
        assert(h.back(1) == "a.com");
    }
    {   // visit must truncate, not just overwrite one slot. Go back 3, visit, then forward far:
        // the four discarded pages must not reappear.
        BrowserHistory h("p0");
        for (int i = 1; i <= 5; ++i) h.visit("p" + to_string(i));
        assert(h.back(3) == "p2");
        h.visit("q");                          // p3, p4, p5 die here
        assert(h.forward(100) == "q");
        assert(h.back(1) == "p2");
        assert(h.forward(100) == "q");         // still only one page ahead
        assert(h.back(100) == "p0");
    }
    {   // steps at the stated maximum of 100, both directions, on a history shorter than that
        BrowserHistory h("h");
        h.visit("x");
        h.visit("y");
        assert(h.back(100) == "h");
        assert(h.forward(100) == "y");
    }
    {   // differential replay: random ops against a dead-simple list-plus-index reference and
        // against the two-stack version, so all three must agree on every returned url
        mt19937 rng(1472);
        BrowserHistory a("home");
        BrowserHistoryStacks b("home");
        vector<string> ref{"home"};
        int cur = 0;
        for (int t = 0; t < 20000; ++t) {
            int op = rng() % 3, steps = 1 + rng() % 100;
            if (op == 0) {
                string u = "u" + to_string(t);
                a.visit(u); b.visit(u);
                ref.resize(cur + 1);
                ref.push_back(u);
                cur = ref.size() - 1;
            } else if (op == 1) {
                cur = max(0, cur - steps);
                assert(a.back(steps) == ref[cur]);
                assert(b.back(steps) == ref[cur]);
            } else {
                cur = min((int)ref.size() - 1, cur + steps);
                assert(a.forward(steps) == ref[cur]);
                assert(b.forward(steps) == ref[cur]);
            }
        }
    }
    {   // 5000 calls, the stated cap, all visits: the cursor version must stay O(1) per call
        BrowserHistory h("start");
        for (int i = 0; i < 5000; ++i) h.visit("page" + to_string(i));
        assert(h.back(5000) == "start");
        assert(h.forward(5000) == "page4999");
    }
    puts("design-browser-history: ok");
}
#endif
