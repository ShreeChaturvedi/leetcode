// PITFALL PROOF: correct output, wrong complexity. Folding k lists into one
// accumulator re-walks the running merge on every step, so the first list's
// nodes pass through all k merges: O(nk), not O(n log k).
#include <cassert>
#include <cstddef>
#include <vector>

struct ListNode { int val; ListNode* next; };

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

ListNode* merge_k_lists(std::vector<ListNode*>& lists) {
    if (lists.empty()) return nullptr;
    ListNode* acc = lists[0];
    for (std::size_t i = 1; i < lists.size(); ++i) {
        acc = merge_two_lists(acc, lists[i]);   // BUG: O(nk) left-to-right fold
    }
    return acc;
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
    // output is right, the cost is the problem
    {
        std::vector<ListNode*> lists{ build({1, 4, 5}), build({1, 3, 4}), build({2, 6}) };
        ListNode* m = merge_k_lists(lists);
        assert((to_vec(m) == std::vector<int>{1, 1, 2, 3, 4, 4, 5, 6}));
        free_list(m);
    }
    return 0;
}
