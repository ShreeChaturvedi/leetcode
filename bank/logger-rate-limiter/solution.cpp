// logger-rate-limiter | LC 359 | Easy | https://leetcode.com/problems/logger-rate-limiter/
// Approaches: 1) hash map message -> next allowed timestamp, O(1) per call  <- primary
//             2) sliding window: queue of (timestamp, message) plus a set, evicting anything older
//                than 10 seconds. Same O(1) amortized, but memory is bounded by the traffic in the
//                last 10 seconds instead of by the number of distinct messages ever seen.
// C++ only: nothing here needs a second language.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: next-allowed-timestamp map. Time O(1) per call, Space O(distinct messages).
// PRIMARY.
// Store, per message, the first timestamp at which it may print again. The window is inclusive at
// the far end: printing at t blocks until t + 10 EXCLUSIVE, so t + 10 itself prints (the sample
// checks exactly this, 11 after 1). Comparing `timestamp >= next[message]` gets that right;
// `timestamp - last > 10` does not, it would reject t + 10.
// The map is only updated when the message actually prints, so a rejected call does not extend the
// window. Bounds: at most 1e4 calls, so at most 1e4 distinct messages; timestamp <= 1e9 and
// 1e9 + 10 is far below INT_MAX, so int arithmetic is safe here.
class Logger {
public:
    Logger() {}

    bool shouldPrintMessage(int timestamp, string message) {
        auto it = nextAllowed_.find(message);
        if (it != nextAllowed_.end() && timestamp < it->second) return false;
        nextAllowed_[message] = timestamp + 10;
        return true;
    }
private:
    unordered_map<string, int> nextAllowed_;
};

// ===== Approach 2: sliding window over the last 10 seconds. Time O(1) amortized, Space O(messages
// inside the window).
// Timestamps arrive non-decreasing, which is what makes this legal: everything older than
// timestamp - 10 can never matter again, so it is dropped from the front of the queue and from the
// set. The set then holds exactly the messages printed within the window, and membership is the
// whole test. This is the version to reach for when the stream is long-running and the map version
// would leak one entry per distinct message forever.
// Eviction condition: an entry printed at p is out of the window once timestamp >= p + 10, matching
// approach 1's boundary.
class LoggerWindow {
public:
    LoggerWindow() {}

    bool shouldPrintMessage(int timestamp, string message) {
        while (!window_.empty() && window_.front().first + 10 <= timestamp) {
            recent_.erase(window_.front().second);
            window_.pop();
        }
        if (recent_.count(message)) return false;
        window_.emplace(timestamp, message);
        recent_.insert(message);
        return true;
    }
private:
    queue<pair<int, string>> window_;
    unordered_set<string> recent_;
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // the exact sequence from the statement
        Logger a;
        LoggerWindow b;
        vector<pair<int, string>> calls{{1, "foo"}, {2, "bar"}, {3, "foo"},
                                        {8, "bar"}, {10, "foo"}, {11, "foo"}};
        vector<bool> want{true, true, false, false, false, true};
        for (size_t i = 0; i < calls.size(); ++i) {
            assert(a.shouldPrintMessage(calls[i].first, calls[i].second) == want[i]);
            assert(b.shouldPrintMessage(calls[i].first, calls[i].second) == want[i]);
        }
    }
    {   // the boundary itself: t + 9 is blocked, t + 10 prints, and printing at t + 10 restarts it
        Logger a;
        assert(a.shouldPrintMessage(0, "m"));
        assert(!a.shouldPrintMessage(9, "m"));
        assert(a.shouldPrintMessage(10, "m"));
        assert(!a.shouldPrintMessage(19, "m"));
        assert(a.shouldPrintMessage(20, "m"));
    }
    {   // a rejected call must NOT push the window forward
        Logger a;
        LoggerWindow b;
        assert(a.shouldPrintMessage(0, "m") && b.shouldPrintMessage(0, "m"));
        for (int t = 1; t <= 9; ++t) {
            assert(!a.shouldPrintMessage(t, "m"));
            assert(!b.shouldPrintMessage(t, "m"));
        }
        assert(a.shouldPrintMessage(10, "m") && b.shouldPrintMessage(10, "m"));
    }
    {   // several messages at the same timestamp, which the statement allows explicitly
        Logger a;
        assert(a.shouldPrintMessage(5, "x"));
        assert(a.shouldPrintMessage(5, "y"));
        assert(!a.shouldPrintMessage(5, "x"));
        assert(a.shouldPrintMessage(5, "z"));
    }
    {   // timestamps at both ends of the stated range
        Logger a;
        assert(a.shouldPrintMessage(0, "edge"));
        assert(a.shouldPrintMessage(1000000000, "edge"));       // way past the window
        assert(!a.shouldPrintMessage(1000000005, "edge"));      // 1e9 + 10 stays inside int
        assert(a.shouldPrintMessage(1000000010, "edge"));
    }
    {   // distinct messages never interfere
        Logger a;
        for (int i = 0; i < 100; ++i) assert(a.shouldPrintMessage(0, "msg" + to_string(i)));
        for (int i = 0; i < 100; ++i) assert(!a.shouldPrintMessage(9, "msg" + to_string(i)));
    }
    {   // 1e4 calls at the stated limit: random non-decreasing timestamps over a small message
        // alphabet, both implementations cross-checked against a replay-the-history oracle
        mt19937 rng(359);
        Logger a;
        LoggerWindow b;
        vector<pair<int, string>> history;
        int t = 0;
        for (int i = 0; i < 10000; ++i) {
            t += (int)(rng() % 4);                              // non-decreasing, sometimes equal
            string m = "m" + to_string(rng() % 12);
            bool oracle = true;                                 // last print of m within 10s?
            for (auto it = history.rbegin(); it != history.rend(); ++it)
                if (it->second == m) { oracle = (t - it->first >= 10); break; }
            bool ra = a.shouldPrintMessage(t, m);
            bool rb = b.shouldPrintMessage(t, m);
            assert(ra == oracle && rb == oracle);
            if (oracle) history.emplace_back(t, m);
        }
    }
    puts("logger-rate-limiter: ok");
}
#endif
