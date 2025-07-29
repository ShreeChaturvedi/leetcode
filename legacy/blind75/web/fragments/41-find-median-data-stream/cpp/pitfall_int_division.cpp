// PITFALL PROOF: even-count median averaged with integer division. Compiles clean,
// truncates. Intended bug only (should return double and divide by 2.0).
#include <cassert>
#include <cstddef>
#include <functional>
#include <queue>
#include <vector>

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
            lo.push(hi.top());
            hi.pop();
        }
    }
    int find_median() const {
        if (lo.size() > hi.size()) {
            return lo.top();
        }
        return (lo.top() + hi.top()) / 2;   // BUG: int / int truncates
    }
private:
    std::priority_queue<int> lo;
    std::priority_queue<int, std::vector<int>, std::greater<int>> hi;
};

int main() {
    // stream 2, 5. tops are 2 and 5, true median 3.5. integer division gives 3.
    MedianFinder m;
    m.add_num(2);
    m.add_num(5);
    assert(m.find_median() == 3);   // wrong: 7 / 2 truncates to 3, not 3.5
    return 0;
}
