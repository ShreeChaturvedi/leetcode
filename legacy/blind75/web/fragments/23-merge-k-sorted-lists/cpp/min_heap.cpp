#include <cassert>
#include <cstddef>
#include <queue>
#include <vector>

struct ListNode {
    int val;
    ListNode* next;
};

// min-heap holds one candidate head per list; pop the smallest, push its successor
ListNode* merge_k_lists(std::vector<ListNode*>& lists) {
    auto worse = [](ListNode* a, ListNode* b) { return a->val > b->val; };
    std::priority_queue<ListNode*, std::vector<ListNode*>, decltype(worse)> heap(worse);
    for (ListNode* head : lists) {
        if (head != nullptr) heap.push(head);   // never push a null head
    }
    ListNode dummy{};
    ListNode* tail = &dummy;
    while (!heap.empty()) {
        ListNode* node = heap.top();            // current global minimum
        heap.pop();
        tail->next = node;                      // splice it onto the result
        tail = node;
        if (node->next != nullptr) heap.push(node->next);   // its successor enters
    }
    return dummy.next;                          // real head, not dummy
}

// build a list from values, empty vector -> nullptr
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
    // empty array of lists => empty
    {
        std::vector<ListNode*> lists{};
        assert(merge_k_lists(lists) == nullptr);
    }
    // array of one empty list => empty
    {
        std::vector<ListNode*> lists{ nullptr };
        assert(merge_k_lists(lists) == nullptr);
    }
    // null entries skipped, only the real list survives (edge: null next never enters)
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
