// PITFALL PROOF: the loop only checks `fast != nullptr`, not `fast->next`.
// Compiles clean and contains only the intended bug. On a CYCLIC list fast never
// becomes null, so it returns true here. On any ACYCLIC list fast->next reaches
// null and `fast->next->next` dereferences null -> crash (UB), which is the bug.
// We assert only the cyclic case, since the acyclic case cannot run without crashing.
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

// BUG: no fast->next check, so the two hops are unguarded
bool has_cycle(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast != nullptr) {
        slow = slow->next;
        fast = fast->next->next;       // derefs null on an acyclic list
        if (slow == fast) {
            return true;
        }
    }
    return false;
}

int main() {
    std::vector<ListNode*> o;
    assert(has_cycle(build({3, 2, 0, -4}, o, 1)) == true);   // cyclic: happens to work
    free_all(o);
    // has_cycle(build({1, 2, 3}, o, -1)) would crash: fast->next->next reads through null.
    return 0;
}
