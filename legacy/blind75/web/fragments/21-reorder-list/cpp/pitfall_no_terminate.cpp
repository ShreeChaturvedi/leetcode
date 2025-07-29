// PITFALL PROOF: omits slow->next = nullptr, so the front tail is never cut loose.
// Compiles clean. The bug is purely logical: after the zipper the list holds a cycle.
// A cyclic list cannot be freed by a plain walk, so this proof leaks on purpose.
#include <cassert>
#include <vector>

struct ListNode {
    int val;
    ListNode* next;
};

ListNode* build(const std::vector<int>& vals) {
    ListNode* head = nullptr;
    ListNode** tail = &head;
    for (const int v : vals) {
        *tail = new ListNode{v, nullptr};
        tail = &(*tail)->next;
    }
    return head;
}

// Floyd cycle detection: proves the corruption without walking forever
bool has_cycle(const ListNode* head) {
    const ListNode* slow = head;
    const ListNode* fast = head;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return true;
    }
    return false;
}

// BUG: never terminates the front half (no slow->next = nullptr)
void reorder_list(ListNode* head) {
    if (head == nullptr || head->next == nullptr) return;
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast->next != nullptr && fast->next->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }
    ListNode* second = slow->next;
    // slow->next = nullptr;  <-- omitted: front tail still points into the back half
    ListNode* prev = nullptr;
    while (second != nullptr) {
        ListNode* next = second->next;
        second->next = prev;
        prev = second;
        second = next;
    }
    ListNode* first = head;
    while (prev != nullptr) {
        ListNode* fnext = first->next;
        ListNode* snext = prev->next;
        first->next = prev;
        prev->next = fnext;
        first = fnext;
        prev = snext;
    }
}

int main() {
    ListNode* a = build({1, 2, 3, 4, 5});
    reorder_list(a);
    // the front tail (node 3) still points at node 4, which the zipper wires back
    // to node 3: nodes 3 and 4 form a cycle instead of a clean 1->5->2->4->3.
    assert(has_cycle(a));
    return 0;
}
