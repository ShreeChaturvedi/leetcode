// PITFALL PROOF: hi is a default priority_queue, a MAX-heap, where a min-heap was
// intended. Compiles clean, wrong median. Intended bug only (missing std::greater).
#include <cassert>
#include <cstddef>
#include <queue>

class MedianFinder {
public:
    void add_num(int num) {
        if (lo.empty() || num <= lo.top()) {
            lo.push(num);
        } else {
            hi.push(num);
        }
        if (lo.size() > hi.size() + 1) {
            hi.push(lo.top());
            lo.pop();
        } else if (hi.size() > lo.size()) {
            lo.push(hi.top());     // pulls hi's MAX, not its min
            hi.pop();
        }
    }
    double find_median() const {
        if (lo.size() > hi.size()) {
            return lo.top();
        }
        return (lo.top() + hi.top()) / 2.0;
    }
private:
    std::priority_queue<int> lo;
    std::priority_queue<int> hi;   // BUG: std::less, a max-heap; hi.top() is the largest
};

int main() {
    // stream 5, 2, 8. correct median is 5. hi's top is its max (8), so the
    // rebalance drags 8 back into lo and the median reads 8.
    MedianFinder m;
    m.add_num(5);
    m.add_num(2);
    m.add_num(8);
    assert(m.find_median() == 8.0);   // wrong: true median of {2,5,8} is 5
    return 0;
}
