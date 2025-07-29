#include <cassert>
#include <vector>
#include <algorithm>
#include <cstddef>

// Sort meetings by start, then any meeting starting before its predecessor ends is an
// unavoidable overlap. Sorted starts make adjacent checks sufficient: a real overlap always
// shows up between neighbors. O(n log n) time, O(1) extra space.
bool can_attend_all(std::vector<std::vector<int>>& intervals) {
    std::sort(intervals.begin(), intervals.end());
    for (std::size_t i = 1; i < intervals.size(); ++i) {
        if (intervals[i][0] < intervals[i - 1][1]) {   // starts before previous ends -> overlap
            return false;
        }
    }
    return true;
}

int main() {
    std::vector<std::vector<int>> empty;
    assert(can_attend_all(empty) == true);                 // no meetings, trivially attendable

    std::vector<std::vector<int>> one{{5, 10}};
    assert(can_attend_all(one) == true);                   // single meeting

    std::vector<std::vector<int>> back_to_back{{0, 5}, {5, 10}, {15, 20}};
    assert(can_attend_all(back_to_back) == true);          // touching endpoints do not overlap

    std::vector<std::vector<int>> clash{{5, 10}, {0, 30}, {15, 20}};
    assert(can_attend_all(clash) == false);                // [0,30] swallows [5,10]

    std::vector<std::vector<int>> unsorted_ok{{7, 10}, {2, 4}};
    assert(can_attend_all(unsorted_ok) == true);           // order independent after the sort

    std::vector<std::vector<int>> overlap{{0, 5}, {3, 10}};
    assert(can_attend_all(overlap) == false);              // 3 < 5, they overlap

    return 0;
}
