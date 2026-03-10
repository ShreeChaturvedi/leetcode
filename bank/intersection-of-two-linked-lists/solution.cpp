// intersection-of-two-linked-lists | LC 160 | Easy | https://leetcode.com/problems/intersection-of-two-linked-lists/
// Approaches: 1) hash set of A's node addresses O(m) space  2) align by length difference, O(1)
//             space  3) two pointers that swap heads, O(1) space, no length pass  <- primary
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

// ===== Approach 3: two pointers, each walks A then B. Time O(m + n), Space O(1). PRIMARY.
// Let a = nodes in A before the meeting point, b = nodes in B before it, c = length of the shared
// tail. Pointer p walks A then B: a + c + b steps to reach the meeting node. Pointer q walks B then
// A: b + c + a steps. Same total, so if the lists intersect they land on the meeting node together
// and the loop stops there. Nothing earlier can match: before its switch each pointer is in a
// distinct list, and after the switch both are at offset t in a+c+b and a+c+b vs b+c+a, so a match
// implies the same node.
//
// Termination when there is NO intersection is the part worth writing down. c = 0, so p walks m
// then n and q walks n then m: both reach nullptr after exactly m + n steps, and nullptr == nullptr
// ends the loop with the right answer. This is why the switch is `p = p ? p->next : headB` rather
// than switching when p->next is null: the null itself has to be visited, or unequal-length lists
// with no intersection loop forever. Each pointer switches exactly once, so the walk is bounded.
class Solution {
public:
    ListNode* getIntersectionNode(ListNode* headA, ListNode* headB) {
        if (!headA || !headB) return nullptr;
        ListNode *p = headA, *q = headB;
        while (p != q) {                              // ends at the meeting node, or at nullptr
            p = p ? p->next : headB;
            q = q ? q->next : headA;
        }
        return p;
    }
};

// ===== Approach 2: measure both lengths, drop the longer one's head start. Time O(m + n), Space O(1).
// The explicit version of the same idea: once the remaining lengths match, the pointers are
// equidistant from every shared node, so a straight parallel walk finds the first common one.
class SolutionAlign {
public:
    ListNode* getIntersectionNode(ListNode* headA, ListNode* headB) {
        auto length = [](ListNode* h) { int k = 0; for (; h; h = h->next) ++k; return k; };
        int la = length(headA), lb = length(headB);
        ListNode *p = headA, *q = headB;
        for (; la > lb; --la) p = p->next;
        for (; lb > la; --lb) q = q->next;
        while (p != q) { p = p->next; q = q->next; }  // both hit nullptr together if disjoint
        return p;
    }
};

// ===== Approach 1: put A's nodes in a hash set, walk B. Time O(m + n), Space O(m).
// Hashes the pointer, not the value: two nodes holding 8 are only the intersection if they are the
// same object. Loses the O(1) memory follow-up but is the first thing anyone writes.
class SolutionSet {
public:
    ListNode* getIntersectionNode(ListNode* headA, ListNode* headB) {
        unordered_set<ListNode*> seen;
        for (ListNode* p = headA; p; p = p->next) seen.insert(p);
        for (ListNode* q = headB; q; q = q->next)
            if (seen.count(q)) return q;
        return nullptr;
    }
};

#ifndef LEETCODE_SUBMIT
// Builds the judge's structure: listA = a-part + shared, listB = b-part + shared.
static void build(const vector<int>& aOnly, const vector<int>& bOnly, const vector<int>& shared,
                  ListNode*& headA, ListNode*& headB, ListNode*& want, vector<ListNode*>& owned) {
    auto chain = [&](const vector<int>& vals, ListNode* tail) {
        ListNode* head = tail;
        for (int i = (int)vals.size() - 1; i >= 0; --i) {
            ListNode* node = new ListNode(vals[i]);
            owned.push_back(node);
            node->next = head;
            head = node;
        }
        return head;
    };
    ListNode* tail = chain(shared, nullptr);
    want = shared.empty() ? nullptr : tail;
    headA = chain(aOnly, tail);
    headB = chain(bOnly, tail);
}
static void check(const vector<int>& aOnly, const vector<int>& bOnly, const vector<int>& shared) {
    ListNode *headA, *headB, *want;
    vector<ListNode*> owned;
    build(aOnly, bOnly, shared, headA, headB, want, owned);
    assert(Solution().getIntersectionNode(headA, headB) == want);
    assert(SolutionAlign().getIntersectionNode(headA, headB) == want);
    assert(SolutionSet().getIntersectionNode(headA, headB) == want);
    // "the lists must retain their original structure": nothing above may rewire a next pointer.
    int la = 0, lb = 0;
    for (ListNode* p = headA; p; p = p->next) ++la;
    for (ListNode* p = headB; p; p = p->next) ++lb;
    assert(la == (int)(aOnly.size() + shared.size()));
    assert(lb == (int)(bOnly.size() + shared.size()));
    for (ListNode* p : owned) delete p;
}
int main() {
    check({4, 1}, {5, 6, 1}, {8, 4, 5});              // sample 1, intersect at '8'
    check({1, 9, 1}, {3}, {2, 4});                    // sample 2, intersect at '2'
    check({2, 6, 4}, {1, 5}, {});                     // sample 3, disjoint: the termination case
    check({}, {}, {7});                               // both heads ARE the intersection
    check({}, {1, 2, 3}, {9});                        // one list is entirely the shared tail
    check({1}, {}, {});                               // disjoint, lengths 1 and 0 is impossible per
                                                      // the constraints but must not hang either
    check({1, 1, 1, 1}, {1, 1}, {1});                 // every value equal: identity decides
    check({1, 2, 3, 4, 5, 6, 7, 8}, {9}, {10});       // very lopsided lengths, intersecting
    check({1, 2, 3, 4, 5, 6, 7, 8}, {9}, {});         // very lopsided lengths, disjoint
    {                                                 // all small shapes, disjoint and intersecting
        for (int a = 0; a <= 4; ++a)
            for (int b = 0; b <= 4; ++b)
                for (int c = 0; c <= 3; ++c) {
                    vector<int> aOnly(a, 1), bOnly(b, 2), shared(c, 3);
                    if (a + c == 0 || b + c == 0) continue;   // 1 <= m, n
                    check(aOnly, bOnly, shared);
                }
    }
    {                                                 // both at the stated limit, 3*10^4 nodes each
        vector<int> aOnly(20000, 1), bOnly(29999, 2), shared(1, 3);
        check(aOnly, bOnly, shared);
        check(aOnly, bOnly, {});                      // and the same shapes with no intersection
    }
    puts("intersection-of-two-linked-lists: ok");
}
#endif
