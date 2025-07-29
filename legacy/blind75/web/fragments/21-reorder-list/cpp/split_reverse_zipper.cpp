#include <cassert>
#include <vector>

struct ListNode {
    int val;
    ListNode* next;
};

// build a singly linked list from values, empty vector -> nullptr
ListNode* build(const std::vector<int>& vals) {
    ListNode* head = nullptr;
    ListNode** tail = &head;
    for (const int v : vals) {
        *tail = new ListNode{v, nullptr};
        tail = &(*tail)->next;
    }
    return head;
}

std::vector<int> to_vec(const ListNode* head) {
    std::vector<int> out;
    for (const ListNode* p = head; p != nullptr; p = p->next) {
        out.push_back(p->val);
    }
    return out;
}

void free_list(ListNode* head) {
    while (head != nullptr) {
        ListNode* nx = head->next;
        delete head;
        head = nx;
    }
}

// split at the middle, reverse the back half, zip the halves
void reorder_list(ListNode* head) {
    if (head == nullptr || head->next == nullptr) return;
    ListNode* slow = head;              // phase 1: find the middle
    ListNode* fast = head;
    while (fast->next != nullptr && fast->next->next != nullptr) {
        slow = slow->next;              // slow advances one
        fast = fast->next->next;        // fast advances two
    }
    ListNode* second = slow->next;      // phase 2: reverse back half
    slow->next = nullptr;               // terminate the front half
    ListNode* prev = nullptr;
    while (second != nullptr) {
        ListNode* next = second->next;  // save before rewiring
        second->next = prev;            // flip the link
        prev = second;                  // advance prev
        second = next;                  // advance second
    }
    ListNode* first = head;             // phase 3: zipper the halves
    while (prev != nullptr) {
        ListNode* fnext = first->next;  // save both successors
        ListNode* snext = prev->next;
        first->next = prev;             // front node -> back node
        prev->next = fnext;             // back node -> next front
        first = fnext;                  // advance first
        prev = snext;                   // advance prev
    }
}

int main() {
    ListNode* a = build({1, 2, 3, 4, 5});
    reorder_list(a);
    assert((to_vec(a) == std::vector<int>{1, 5, 2, 4, 3}));
    free_list(a);

    ListNode* b = build({1, 2, 3, 4});           // even length
    reorder_list(b);
    assert((to_vec(b) == std::vector<int>{1, 4, 2, 3}));
    free_list(b);

    ListNode* c = build({1, 2});                 // shortest reorder
    reorder_list(c);
    assert((to_vec(c) == std::vector<int>{1, 2}));
    free_list(c);

    ListNode* d = build({7});                    // edge: single node, early return
    reorder_list(d);
    assert((to_vec(d) == std::vector<int>{7}));
    free_list(d);

    ListNode* e = build({});                     // edge: empty, early return
    reorder_list(e);
    assert(e == nullptr);
    free_list(e);

    return 0;
}
