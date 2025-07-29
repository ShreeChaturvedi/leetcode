// PITFALL PROOF: no dummy node. Compiles clean, wrong result when the target is the head.
// The bug is purely logical: without a dummy, removing the first node is a special case
// this code never handles.
#include <cassert>
#include <vector>
#include <cstddef>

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

// BUG: the predecessor walk is right for any interior target, but a head target
// (n == len) drives the step count to -1, so before never moves. The splice drops
// the 2nd node and the original head is returned unchanged.
ListNode* remove_nth_from_end(ListNode* head, int n) {
    std::size_t len = 0;
    for (ListNode* p = head; p != nullptr; p = p->next) {
        ++len;
    }
    ListNode* before = head;
    for (int i = 0; i < static_cast<int>(len) - n - 1; ++i) {
        before = before->next;
    }
    before->next = before->next->next;
    return head;
}

int main() {
    ListNode* ok = remove_nth_from_end(build({1, 2, 3, 4, 5}), 2);   // interior target works
    assert((to_vec(ok) == std::vector<int>{1, 2, 3, 5}));
    free_list(ok);

    ListNode* bad = remove_nth_from_end(build({1, 2}), 2);           // should be [2]
    assert((to_vec(bad) == std::vector<int>{1}));                    // BUG: keeps head, drops 2nd
    free_list(bad);

    return 0;
}
