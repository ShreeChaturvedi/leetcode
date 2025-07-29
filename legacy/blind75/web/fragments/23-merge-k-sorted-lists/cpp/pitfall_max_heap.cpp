// PITFALL PROOF: comparator uses <, which makes a MAX-heap in std::priority_queue.
// Compiles clean; pops the LARGEST val first, the opposite of what a merge needs.
// A min-heap needs > (std::greater on val) so the smallest floats to the top.
#include <cassert>
#include <queue>
#include <vector>

struct ListNode { int val; ListNode* next; };

int main() {
    ListNode a{1, nullptr}, b{3, nullptr}, c{6, nullptr};
    auto cmp = [](ListNode* x, ListNode* y) { return x->val < y->val; };   // BUG: min wanted
    std::priority_queue<ListNode*, std::vector<ListNode*>, decltype(cmp)> heap(cmp);
    heap.push(&a);
    heap.push(&b);
    heap.push(&c);
    // max-heap: pops 6, then 3, then 1 -> descending, not the smallest first
    assert(heap.top()->val == 6);
    heap.pop();
    assert(heap.top()->val == 3);
    heap.pop();
    assert(heap.top()->val == 1);
    return 0;
}
