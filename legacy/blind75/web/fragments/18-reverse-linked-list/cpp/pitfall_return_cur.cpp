// PITFALL PROOF: returns cur instead of prev. Compiles clean, wrong result.
// The loop exits with cur == null, so this hands back an empty list.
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

// BUG: returns cur, which is null at loop exit; prev is the real new head
ListNode* reverse_list(ListNode* head) {
    ListNode* prev = nullptr;
    ListNode* cur = head;
    while (cur != nullptr) {
        ListNode* next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    return cur;
}

int main() {
    ListNode* a = reverse_list(build({1, 2, 3, 4}));
    assert(a == nullptr);   // returns null, the reversed list (prev) is dropped and leaked
    return 0;
}
