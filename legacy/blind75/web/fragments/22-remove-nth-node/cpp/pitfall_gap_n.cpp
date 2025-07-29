// PITFALL PROOF: opens the gap with n hops instead of n+1. Compiles clean, removes the
// wrong node. The bug is purely logical: trail ends on the target, not its predecessor.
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

// BUG: loop runs n times, not n+1, so trail lands ON the target and trail->next
// skips the node AFTER it. Removes the (n-1)-th from end instead of the n-th.
ListNode* remove_nth_from_end(ListNode* head, int n) {
    ListNode dummy{0, head};
    ListNode* lead = &dummy;
    ListNode* trail = &dummy;
    for (int i = 0; i < n; ++i) {
        lead = lead->next;
    }
    while (lead != nullptr) {
        lead = lead->next;
        trail = trail->next;
    }
    trail->next = trail->next->next;
    return dummy.next;
}

int main() {
    ListNode* bad = remove_nth_from_end(build({1, 2, 3, 4, 5}), 2);  // should be [1,2,3,5]
    assert((to_vec(bad) == std::vector<int>{1, 2, 3, 4}));           // BUG: drops the last node
    free_list(bad);

    return 0;
}
