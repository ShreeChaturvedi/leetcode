#include <cassert>
#include <vector>
#include <cstddef>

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

// pass one counts the length, pass two stops on the predecessor
ListNode* remove_nth_from_end(ListNode* head, int n) {
    std::size_t len = 0;
    for (ListNode* p = head; p != nullptr; p = p->next) {
        ++len;
    }
    ListNode dummy{0, head};                 // uniform first-node removal
    ListNode* before = &dummy;
    std::size_t stop = len - n;              // predecessor is `stop` hops away
    for (std::size_t i = 0; i < stop; ++i) {
        before = before->next;
    }
    before->next = before->next->next;       // splice the target out
    return dummy.next;                       // real head, not dummy
}

int main() {
    ListNode* a = remove_nth_from_end(build({1, 2, 3, 4, 5}), 2);
    assert((to_vec(a) == std::vector<int>{1, 2, 3, 5}));
    free_list(a);

    ListNode* b = remove_nth_from_end(build({1}), 1);       // single node -> empty
    assert(b == nullptr);
    free_list(b);

    ListNode* c = remove_nth_from_end(build({1, 2}), 1);    // remove the tail
    assert((to_vec(c) == std::vector<int>{1}));
    free_list(c);

    ListNode* d = remove_nth_from_end(build({1, 2}), 2);    // edge: remove head, n == len
    assert((to_vec(d) == std::vector<int>{2}));
    free_list(d);

    ListNode* e = remove_nth_from_end(build({7, 8, 9}), 3); // edge: remove head, len 3
    assert((to_vec(e) == std::vector<int>{8, 9}));
    free_list(e);

    return 0;
}
