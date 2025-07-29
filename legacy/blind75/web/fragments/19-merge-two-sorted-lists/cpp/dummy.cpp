#include <cassert>
#include <vector>
#include <cstddef>

struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    explicit ListNode(int v) : val(v), next(nullptr) {}
};

// splice the smaller head onto a dummy-rooted result, one tail walk
ListNode* merge_two_lists(ListNode* a, ListNode* b) {
    ListNode dummy{};                       // next holds the head
    ListNode* tail = &dummy;
    while (a != nullptr && b != nullptr) {
        if (a->val <= b->val) {             // ties take a, stable
            tail->next = a;                 // splice a's head
            a = a->next;                    // advance the taken list
        } else {
            tail->next = b;
            b = b->next;
        }
        tail = tail->next;                  // tail follows the node
    }
    tail->next = (a != nullptr) ? a : b;    // append the survivor
    return dummy.next;                      // real head, not dummy
}

// build a list from values, return its head
static ListNode* build(const std::vector<int>& xs) {
    ListNode dummy{};
    ListNode* t = &dummy;
    for (int x : xs) { t->next = new ListNode(x); t = t->next; }
    return dummy.next;
}
static std::vector<int> to_vec(ListNode* h) {
    std::vector<int> out;
    for (ListNode* p = h; p != nullptr; p = p->next) out.push_back(p->val);
    return out;
}
static void free_list(ListNode* h) {
    while (h != nullptr) { ListNode* n = h->next; delete h; h = n; }
}

int main() {
    // example: [1,2,4] + [1,3,4] => [1,1,2,3,4,4]
    {
        ListNode* m = merge_two_lists(build({1, 2, 4}), build({1, 3, 4}));
        assert((to_vec(m) == std::vector<int>{1, 1, 2, 3, 4, 4}));
        free_list(m);
    }
    // both empty => empty
    {
        ListNode* m = merge_two_lists(nullptr, nullptr);
        assert(m == nullptr);
    }
    // one empty => the other, unchanged
    {
        ListNode* m = merge_two_lists(nullptr, build({0}));
        assert((to_vec(m) == std::vector<int>{0}));
        free_list(m);
    }
    // survivor append: one list wholly precedes the other
    {
        ListNode* m = merge_two_lists(build({1, 2, 3}), build({4, 5, 6}));
        assert((to_vec(m) == std::vector<int>{1, 2, 3, 4, 5, 6}));
        free_list(m);
    }
    // negatives and duplicates
    {
        ListNode* m = merge_two_lists(build({-5, -5, 2}), build({-5, 3}));
        assert((to_vec(m) == std::vector<int>{-5, -5, -5, 2, 3}));
        free_list(m);
    }
    return 0;
}
