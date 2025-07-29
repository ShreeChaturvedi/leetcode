#include <cassert>
#include <cstddef>
#include <functional>
#include <queue>
#include <vector>

// Two heaps: lo (max-heap) holds the low half, hi (min-heap) the high half.
// Invariant: lo.size() == hi.size() or lo.size() == hi.size() + 1.
class MedianFinder {
public:
    void add_num(int num) {
        if (lo.empty() || num <= lo.top()) {
            lo.push(num);              // belongs in the low half
        } else {
            hi.push(num);              // belongs in the high half
        }
        if (lo.size() > hi.size() + 1) {
            hi.push(lo.top());         // spill lo's max up
            lo.pop();
        } else if (hi.size() > lo.size()) {
            lo.push(hi.top());         // spill hi's min down
            hi.pop();
        }
    }
    double find_median() const {
        if (lo.size() > hi.size()) {
            return lo.top();           // odd count, lo holds the middle
        }
        return (lo.top() + hi.top()) / 2.0;   // even, average both tops
    }
private:
    std::priority_queue<int> lo;                                       // max-heap, low half
    std::priority_queue<int, std::vector<int>, std::greater<int>> hi;  // min-heap, high half
};

int main() {
    // animation stream 5, 2, 8, 1, 9 with the running median after each add
    MedianFinder m;
    m.add_num(5); assert(m.find_median() == 5.0);
    m.add_num(2); assert(m.find_median() == 3.5);
    m.add_num(8); assert(m.find_median() == 5.0);
    m.add_num(1); assert(m.find_median() == 3.5);
    m.add_num(9); assert(m.find_median() == 5.0);   // sorted: 1 2 5 8 9

    // classic small case
    MedianFinder a;
    a.add_num(1);
    a.add_num(2);
    assert(a.find_median() == 1.5);
    a.add_num(3);
    assert(a.find_median() == 2.0);

    // edge: single element, then negatives averaged
    MedianFinder b;
    b.add_num(-4);
    assert(b.find_median() == -4.0);
    b.add_num(-1);
    assert(b.find_median() == -2.5);

    // edge: duplicates collapse to the same median
    MedianFinder c;
    c.add_num(3);
    c.add_num(3);
    c.add_num(3);
    assert(c.find_median() == 3.0);

    return 0;
}
