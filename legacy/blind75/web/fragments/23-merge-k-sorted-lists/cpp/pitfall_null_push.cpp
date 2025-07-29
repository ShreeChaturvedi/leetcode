// PITFALL PROOF: pushes node->next with no null check. On a list's last node
// node->next is null, and the next heap.top() comparison dereferences that null
// pointer -> crash. The buggy function is shown verbatim but NOT run (it would
// segfault); main asserts the exact precondition it ignores.
#include <cassert>
#include <queue>
#include <vector>

struct ListNode { int val; ListNode* next; };

[[maybe_unused]] static ListNode* buggy_merge(std::vector<ListNode*>& lists) {
    auto worse = [](ListNode* a, ListNode* b) { return a->val > b->val; };
    std::priority_queue<ListNode*, std::vector<ListNode*>, decltype(worse)> heap(worse);
    for (ListNode* head : lists) {
        if (head != nullptr) heap.push(head);
    }
    ListNode dummy{};
    ListNode* tail = &dummy;
    while (!heap.empty()) {
        ListNode* node = heap.top();
        heap.pop();
        tail->next = node;
        tail = node;
        heap.push(node->next);   // BUG: no null check, pushes null at a list tail
    }
    return dummy.next;
}

int main() {
    ListNode tail_node{6, nullptr};        // a list's last element
    assert(tail_node.next == nullptr);     // buggy_merge would heap.push(this null),
                                           // then dereference it on the next compare
    return 0;
}
