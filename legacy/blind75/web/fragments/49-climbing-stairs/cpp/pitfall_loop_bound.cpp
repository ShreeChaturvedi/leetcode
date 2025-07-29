// PITFALL PROOF: loop bound i < n instead of i <= n. Compiles clean, wrong result.
// It runs one iteration too few, so cur ends holding ways(n-1). Step n itself never gets
// filled. The bound must be i <= n.
#include <cassert>

int climb_stairs(int n) {
    int prev = 1;
    int cur = 1;
    for (int i = 2; i < n; ++i) {     // BUG: stops before n
        int next = prev + cur;
        prev = cur;
        cur = next;
    }
    return cur;
}

int main() {
    assert(climb_stairs(2) == 1);   // wrong, the real answer is 2 (holds ways(1))
    assert(climb_stairs(5) == 5);   // wrong, the real answer is 8 (holds ways(4))
    return 0;
}
