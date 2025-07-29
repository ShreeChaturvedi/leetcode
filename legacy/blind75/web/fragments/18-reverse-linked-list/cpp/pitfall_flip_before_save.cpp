// PITFALL PROOF: flips cur->next before saving next. Compiles clean, wrong result.
// The bug is purely logical: next reads the pointer we just overwrote.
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

// BUG: rewires cur->next before saving it
ListNode* reverse_list(ListNode* head) {
    ListNode* prev = nullptr;
    ListNode* cur = head;
    while (cur != nullptr) {
        cur->next = prev;              // flip first...
        ListNode* next = cur->next;    // ...then save
        prev = cur;
        cur = next;
    }
    return prev;
}

int main() {
    ListNode* a = reverse_list(build({1, 2, 3, 4}));
    // on the first node prev is null, so cur becomes null and the loop quits:
    // it returns just [1] and leaks 2, 3, 4.
    assert((to_vec(a) == std::vector<int>{1}));
    free_list(a);
    return 0;
}
