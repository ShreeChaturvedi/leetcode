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

// reverse the rest, then hook head onto its new tail
ListNode* reverse_list(ListNode* head) {
    if (head == nullptr || head->next == nullptr) {
        return head;               // empty or single node
    }
    ListNode* new_head = reverse_list(head->next);
    head->next->next = head;       // successor points back at head
    head->next = nullptr;          // head becomes the new tail
    return new_head;               // deepest node, unchanged up the stack
}

int main() {
    ListNode* a = reverse_list(build({1, 2, 3, 4, 5}));
    assert((to_vec(a) == std::vector<int>{5, 4, 3, 2, 1}));
    free_list(a);

    ListNode* b = reverse_list(build({1, 2}));
    assert((to_vec(b) == std::vector<int>{2, 1}));
    free_list(b);

    ListNode* c = reverse_list(build({7}));           // single node
    assert((to_vec(c) == std::vector<int>{7}));
    free_list(c);

    ListNode* d = reverse_list(build({}));            // empty list
    assert(d == nullptr);
    free_list(d);

    return 0;
}
