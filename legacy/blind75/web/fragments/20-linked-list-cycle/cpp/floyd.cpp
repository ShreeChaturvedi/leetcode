#include <cassert>
#include <cstddef>
#include <vector>

struct ListNode {
    int val;
    ListNode* next;
};

// build a list; if pos >= 0 the tail links back to node[pos] to form a cycle.
// owned keeps every node so a cyclic list can be freed without walking forever.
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

// slow +1, fast +2, they meet iff a cycle exists
bool has_cycle(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;         // one step
        fast = fast->next->next;   // two steps
        if (slow == fast) {
            return true;           // same node, cycle
        }
    }
    return false;                  // fast hit null, acyclic
}

int main() {
    std::vector<ListNode*> o;
    assert(has_cycle(build({3, 2, 0, -4}, o, 1)) == true);   // example: tail -> index 1
    free_all(o);
    assert(has_cycle(build({1, 2}, o, 0)) == true);          // example: tail -> index 0
    free_all(o);
    assert(has_cycle(build({1}, o, -1)) == false);           // example: single, no cycle
    free_all(o);
    assert(has_cycle(build({}, o, -1)) == false);            // edge: empty list
    free_all(o);
    assert(has_cycle(build({1}, o, 0)) == true);             // edge: single node self-loop
    free_all(o);
    assert(has_cycle(build({1, 2, 3, 4, 5}, o, -1)) == false);
    free_all(o);
    return 0;
}
