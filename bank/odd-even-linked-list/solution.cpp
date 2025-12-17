// odd-even-linked-list | LC 328 | Medium | https://leetcode.com/problems/odd-even-linked-list/
// Approaches: 1) two interleaved pointers, splice in place, O(1) space  <- primary
//             2) collect the two chains into vectors, then relink. O(n) space, kept as the contrast.
#include <bits/stdc++.h>
using namespace std;

// LeetCode already declares ListNode; repeated here so the file compiles standalone.
// Paste from `class Solution` down.
struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

// ===== Approach 1: weave two lists apart in place. Time O(n), Space O(1). PRIMARY.
// Indices, not values: node 1 is odd, node 2 is even. Walk one pointer down the odd chain and one
// down the even chain at the same time, each hopping two nodes. `evenHead` is saved on the first
// step because the odd tail has to be stitched onto it at the end, and by then the original second
// node is unreachable from the odd chain.
//
// The loop condition is `even && even->next`, checked in that order. `even` guards odd lengths
// (the even chain runs out first), `even->next` guards even lengths (there is no next odd node to
// move to). Both must hold before `odd->next = even->next` is legal.
class Solution {
public:
    ListNode* oddEvenList(ListNode* head) {
        if (!head || !head->next) return head;        // 0 or 1 node: nothing to interleave
        ListNode* odd = head;
        ListNode* even = head->next;
        ListNode* evenHead = even;                    // where the odd tail will point at the end
        while (even && even->next) {
            odd->next = even->next;                   // skip over the even node
            odd = odd->next;
            even->next = odd->next;                   // skip over the odd node
            even = even->next;
        }
        odd->next = evenHead;                         // odd chain, then the whole even chain
        return head;
    }
};

// ===== Approach 2: buffer both chains, then relink. Time O(n), Space O(n). Fails the stated
// O(1)-space requirement, kept because it makes the pointer surgery above obvious: this is what
// the in-place version is doing, just without the vectors.
class SolutionBuffer {
public:
    ListNode* oddEvenList(ListNode* head) {
        vector<ListNode*> odds, evens;
        int i = 1;
        for (ListNode* p = head; p; p = p->next, ++i) (i & 1 ? odds : evens).push_back(p);
        odds.insert(odds.end(), evens.begin(), evens.end());
        if (odds.empty()) return nullptr;
        for (size_t k = 0; k + 1 < odds.size(); ++k) odds[k]->next = odds[k + 1];
        odds.back()->next = nullptr;
        return odds[0];
    }
};

#ifndef LEETCODE_SUBMIT
static ListNode* build(const vector<int>& v) {
    ListNode dummy(0);
    ListNode* t = &dummy;
    for (int x : v) { t->next = new ListNode(x); t = t->next; }
    return dummy.next;
}
static vector<int> dump(ListNode* h) {
    vector<int> v;
    for (; h; h = h->next) v.push_back(h->val);
    return v;
}
static void freeList(ListNode* h) { while (h) { ListNode* n = h->next; delete h; h = n; } }

template <class S>
static void runAll(const char* who) {
    { // sample 1
        ListNode* h = build({1, 2, 3, 4, 5});
        ListNode* r = S().oddEvenList(h);
        assert((dump(r) == vector<int>{1, 3, 5, 2, 4}));
        freeList(r);
    }
    { // sample 2, even length
        ListNode* h = build({2, 1, 3, 5, 6, 4, 7});
        ListNode* r = S().oddEvenList(h);
        assert((dump(r) == vector<int>{2, 3, 6, 7, 1, 5, 4}));
        freeList(r);
    }
    { // empty list: the constraint allows 0 nodes
        assert(S().oddEvenList(nullptr) == nullptr);
    }
    { // single node
        ListNode* h = build({9});
        ListNode* r = S().oddEvenList(h);
        assert((dump(r) == vector<int>{9}));
        freeList(r);
    }
    { // two nodes: already split, must not lose the tail
        ListNode* h = build({1, 2});
        ListNode* r = S().oddEvenList(h);
        assert((dump(r) == vector<int>{1, 2}));
        freeList(r);
    }
    { // three nodes: odd length, the `even` guard is the one that fires
        ListNode* h = build({1, 2, 3});
        ListNode* r = S().oddEvenList(h);
        assert((dump(r) == vector<int>{1, 3, 2}));
        freeList(r);
    }
    { // negative values at the stated bound, all equal, order must be stable
        ListNode* h = build({-1000000, -1000000, 1000000, 1000000});
        ListNode* r = S().oddEvenList(h);
        assert((dump(r) == vector<int>{-1000000, 1000000, -1000000, 1000000}));
        freeList(r);
    }
    { // n at the stated limit, 10^4 nodes: odds then evens by index
        const int n = 10000;
        vector<int> v(n);
        iota(v.begin(), v.end(), 0);
        ListNode* r = S().oddEvenList(build(v));
        vector<int> got = dump(r), want;
        for (int i = 0; i < n; i += 2) want.push_back(i);      // index 1,3,5.. -> value 0,2,4..
        for (int i = 1; i < n; i += 2) want.push_back(i);
        assert(got == want);
        assert((int)got.size() == n);
        freeList(r);
    }
    (void)who;
}

int main() {
    runAll<Solution>("in place");
    runAll<SolutionBuffer>("buffered");
    puts("odd-even-linked-list: ok");
}
#endif
