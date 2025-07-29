// PITFALL PROOF: collision test compares node values, not addresses.
// Compiles clean and contains only the intended bug (the guard is correct here).
// On an acyclic list with two equal-valued nodes it reports a phantom cycle.
#include <cassert>
#include <cstddef>
#include <vector>

struct ListNode {
    int val;
    ListNode* next;
};

ListNode* build(const std::vector<int>& vals, std::vector<ListNode*>& owned, int pos = -1) {
    for (const int v : vals) owned.push_back(new ListNode{v, nullptr});
    for (std::size_t i = 0; i + 1 < owned.size(); ++i) owned[i]->next = owned[i + 1];
    if (pos >= 0 && !owned.empty()) owned.back()->next = owned[static_cast<std::size_t>(pos)];
    return owned.empty() ? nullptr : owned.front();
}

void free_all(std::vector<ListNode*>& owned) {
    for (ListNode* p : owned) delete p;
    owned.clear();
}

// BUG: compares payloads, so equal values on distinct nodes look like a collision
bool has_cycle(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow->val == fast->val) {  // compares payloads, not addresses
            return true;
        }
    }
    return false;
}

int main() {
    std::vector<ListNode*> o;
    // acyclic list: after one iteration slow is node 7 (index 1), fast is node 7 (index 2).
    // equal values -> phantom cycle. The correct pointer test would return false.
    assert(has_cycle(build({1, 7, 7, 3}, o, -1)) == true);
    free_all(o);
    return 0;
}
