// online-stock-span | LC 901 | Medium | https://leetcode.com/problems/online-stock-span/
// Approaches: 1) monotonic stack of (price, span), amortized O(1) per call <- primary
//             2) stack of indices into a kept price array, same idea spelled out
// The span of today is 1 plus the spans of the consecutive earlier days that are strictly cheaper.
// When a day is swallowed it can never be the answer to a later query: anything that beats today
// beats it too. So collapse it into today's span and drop it. Each price is pushed once and popped
// once, so n calls cost O(n) total even though a single call can pop many entries.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: monotonic stack of (price, span). Amortized O(1) per next, O(n) space. PRIMARY.
// The stack is strictly decreasing in price from bottom to top.
class StockSpanner {
    vector<pair<int, int>> st;  // (price, span already absorbed by that price)
public:
    StockSpanner() {}

    int next(int price) {
        int span = 1;
        while (!st.empty() && st.back().first <= price) {
            span += st.back().second;
            st.pop_back();
        }
        st.push_back({price, span});
        return span;
    }
};

// ===== Approach 2: keep every price, stack holds indices of the "previous strictly greater" chain.
// Same complexity, and it is the version that generalizes when you also need the index of the day
// that ended the span (next-greater-element problems ask for exactly that).
class StockSpanner2 {
    vector<int> prices;
    vector<int> st;  // indices, prices[st] strictly decreasing
public:
    StockSpanner2() {}

    int next(int price) {
        int i = (int)prices.size();
        prices.push_back(price);
        while (!st.empty() && prices[st.back()] <= price) st.pop_back();
        int span = st.empty() ? i + 1 : i - st.back();
        st.push_back(i);
        return span;
    }
};

// Reference: recount the span by scanning backwards. O(n) per call, used to cross-check.
struct SpannerBrute {
    vector<int> prices;
    int next(int price) {
        prices.push_back(price);
        int span = 0;
        for (int i = (int)prices.size() - 1; i >= 0 && prices[i] <= price; --i) ++span;
        return span;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {  // the operation sequence from the statement
        StockSpanner s;
        vector<int> in{100, 80, 60, 70, 60, 75, 85};
        vector<int> want{1, 1, 1, 2, 1, 4, 6};
        for (size_t i = 0; i < in.size(); ++i) assert(s.next(in[i]) == want[i]);
    }
    {  // strictly increasing: each day swallows everything before it
        StockSpanner s;
        for (int i = 1; i <= 10; ++i) assert(s.next(i) == i);
    }
    {  // strictly decreasing: every span is 1
        StockSpanner s;
        for (int i = 10; i >= 1; --i) assert(s.next(i) == 1);
    }
    {  // ties count: the comparison is "less than or equal", not "less than"
        StockSpanner s;
        for (int i = 1; i <= 5; ++i) assert(s.next(7) == i);
    }
    {  // single call, price at both stated bounds
        StockSpanner a;
        assert(a.next(1) == 1);
        StockSpanner b;
        assert(b.next(100000) == 1);
    }
    {  // both implementations against the brute force on random data
        mt19937 rng(901);
        for (int trial = 0; trial < 30; ++trial) {
            StockSpanner s1;
            StockSpanner2 s2;
            SpannerBrute bf;
            for (int i = 0; i < 200; ++i) {
                int p = (int)(rng() % 20) + 1;  // small range so ties are common
                int want = bf.next(p);
                assert(s1.next(p) == want);
                assert(s2.next(p) == want);
            }
        }
    }
    {  // 10^4 calls, the stated call limit, on a sawtooth. O(n^2) would be 10^8 comparisons.
        StockSpanner s;
        long long total = 0;
        for (int i = 0; i < 10000; ++i) total += s.next(i % 100 + 1);
        assert(total > 0);
        StockSpanner asc;
        assert(asc.next(1) == 1);
        for (int i = 2; i <= 10000; ++i) assert(asc.next(i) == i);  // worst case: one giant pop chain
    }
    puts("online-stock-span: ok");
}
#endif
