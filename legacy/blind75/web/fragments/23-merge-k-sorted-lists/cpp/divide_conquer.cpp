#include <cassert>
#include <cstddef>
#include <vector>

struct ListNode {
    int val;
    ListNode* next;
};

// problem 19: splice the smaller head onto a dummy-rooted result
ListNode* merge_two_lists(ListNode* a, ListNode* b) {
    ListNode dummy{};
    ListNode* tail = &dummy;
    while (a != nullptr && b != nullptr) {
        if (a->val <= b->val) { tail->next = a; a = a->next; }
        else                  { tail->next = b; b = b->next; }
        tail = tail->next;
    }
    tail->next = (a != nullptr) ? a : b;
    return dummy.next;
}

// pair the lists off and merge halves, reusing the two-list merge
ListNode* merge_range(std::vector<ListNode*>& lists, std::size_t lo, std::size_t hi) {
    if (lo == hi) return lists[lo];             // single list, nothing to merge
    std::size_t mid = lo + (hi - lo) / 2;
    ListNode* left = merge_range(lists, lo, mid);
    ListNode* right = merge_range(lists, mid + 1, hi);
    return merge_two_lists(left, right);        // reuse the two-list merge
}
ListNode* merge_k_lists(std::vector<ListNode*>& lists) {
    if (lists.empty()) return nullptr;          // no lists, empty result
    return merge_range(lists, 0, lists.size() - 1);
}

static ListNode* build(const std::vector<int>& xs) {
    ListNode dummy{};
    ListNode* t = &dummy;
    for (const int x : xs) { t->next = new ListNode{x, nullptr}; t = t->next; }
    return dummy.next;
}
static std::vector<int> to_vec(const ListNode* h) {
    std::vector<int> out;
    for (const ListNode* p = h; p != nullptr; p = p->next) out.push_back(p->val);
    return out;
}
static void free_list(ListNode* h) {
    while (h != nullptr) { ListNode* n = h->next; delete h; h = n; }
}

int main() {
    // example: [[1,4,5],[1,3,4],[2,6]] => [1,1,2,3,4,4,5,6]
    {
        std::vector<ListNode*> lists{ build({1, 4, 5}), build({1, 3, 4}), build({2, 6}) };
        ListNode* m = merge_k_lists(lists);
        assert((to_vec(m) == std::vector<int>{1, 1, 2, 3, 4, 4, 5, 6}));
        free_list(m);
    }
    // empty array of lists => empty (guard avoids size() - 1 underflow)
    {
        std::vector<ListNode*> lists{};
        assert(merge_k_lists(lists) == nullptr);
    }
    // single list, returned as-is
    {
        std::vector<ListNode*> lists{ build({0, 1, 2}) };
        ListNode* m = merge_k_lists(lists);
        assert((to_vec(m) == std::vector<int>{0, 1, 2}));
        free_list(m);
    }
    // empty lists mixed in, merged out
    {
        std::vector<ListNode*> lists{ nullptr, build({2}), nullptr };
        ListNode* m = merge_k_lists(lists);
        assert((to_vec(m) == std::vector<int>{2}));
        free_list(m);
    }
    // negatives and duplicates across lists
    {
        std::vector<ListNode*> lists{ build({-3, 3}), build({-1, 0}), build({-3, -3, 5}) };
        ListNode* m = merge_k_lists(lists);
        assert((to_vec(m) == std::vector<int>{-3, -3, -3, -1, 0, 3, 5}));
        free_list(m);
    }
    return 0;
}
