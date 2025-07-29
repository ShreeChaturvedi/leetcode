#include <cassert>
#include <vector>
#include <cstddef>

struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    explicit ListNode(int v) : val(v), next(nullptr) {}
};

// the smaller head owns the merge of everything behind it
ListNode* merge_two_lists(ListNode* a, ListNode* b) {
    if (a == nullptr) return b;   // a empty, b is the whole merge
    if (b == nullptr) return a;
    if (a->val <= b->val) {
        a->next = merge_two_lists(a->next, b);
        return a;
    }
    b->next = merge_two_lists(a, b->next);
    return b;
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
    // survivor: one list wholly precedes the other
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
