#include <cassert>

// ways(i) = ways(i-1) + ways(i-2), two rolling variables, no table
int climb_stairs(int n) {
    int prev = 1;                 // ways to stand at the ground, step 0
    int cur = 1;                  // ways to reach step 1
    for (int i = 2; i <= n; ++i) {
        int next = prev + cur;    // ways(i) from the two steps below
        prev = cur;               // slide the window up
        cur = next;
    }
    return cur;                   // ways to reach step n
}

int main() {
    assert(climb_stairs(1) == 1);          // edge: loop never runs, base seed
    assert(climb_stairs(2) == 2);
    assert(climb_stairs(3) == 3);
    assert(climb_stairs(4) == 5);
    assert(climb_stairs(5) == 8);
    assert(climb_stairs(45) == 1836311903); // upper bound, still inside signed int
    return 0;
}
