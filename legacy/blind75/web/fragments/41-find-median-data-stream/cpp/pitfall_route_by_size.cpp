// PITFALL PROOF: routes each number to whichever heap is smaller instead of
// comparing with lo's top. Compiles clean, wrong median. Intended bug only.
#include <cassert>
#include <cstddef>
#include <functional>
#include <queue>
#include <vector>

class MedianFinder {
public:
    void add_num(int num) {
        if (lo.size() <= hi.size()) {
            lo.push(num);          // BUG: balances sizes, ignores value
        } else {
            hi.push(num);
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
    std::priority_queue<int, std::vector<int>, std::greater<int>> hi;
};

int main() {
    // stream 5, 2, 8. correct median is 5. size-routing lands 8 in lo, so lo's
    // top becomes 8 and the median comes back as 8.
    MedianFinder m;
    m.add_num(5);
    m.add_num(2);
    m.add_num(8);
    assert(m.find_median() == 8.0);   // wrong: true median of {2,5,8} is 5
    return 0;
}
