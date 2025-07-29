// PITFALL PROOF: the zipper reads fnext after overwriting first->next.
// Compiles clean. The bug is purely logical: fnext ends up equal to prev, so a
// node points at itself and the front tail is lost. The result is a cycle, so
// this proof leaks on purpose (a cyclic list cannot be freed by a plain walk).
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

// correct split + reverse, then a BUGGY zipper
void reorder_list(ListNode* head) {
    if (head == nullptr || head->next == nullptr) return;
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast->next != nullptr && fast->next->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }
    ListNode* second = slow->next;
    slow->next = nullptr;
    ListNode* prev = nullptr;
    while (second != nullptr) {
        ListNode* next = second->next;
        second->next = prev;
        prev = second;
        second = next;
    }
    ListNode* first = head;
    while (prev != nullptr) {
        ListNode* snext = prev->next;
        first->next = prev;             // rewire first...
        ListNode* fnext = first->next;  // BUG: reads the overwritten link, fnext == prev
        prev->next = fnext;
        first = fnext;
        prev = snext;
    }
}

int main() {
    ListNode* a = build({1, 2, 3, 4, 5});
    reorder_list(a);
    // node 5 is wired to point at itself (fnext == prev), so the walk loops.
    assert(has_cycle(a));
    return 0;
}
