// copy-list-with-random-pointer | LC 138 | Medium | https://leetcode.com/problems/copy-list-with-random-pointer/
// Approaches: 1) interleave the copy into the original, O(1) extra space  <- primary
//             2) hash map old -> new, O(n) space
#include <bits/stdc++.h>
using namespace std;

// LeetCode supplies this definition in the editor.
class Node {
public:
    int val;
    Node* next;
    Node* random;
    Node(int _val) { val = _val; next = NULL; random = NULL; }
};

// ===== Approach 1: weave, wire, unweave. Time O(n), Space O(1) beyond the output. PRIMARY.
// Pass 1 splices each copy right after its original: A -> A' -> B -> B' -> ...  That makes
// "the copy of X" reachable as X->next, with no map. Pass 2 sets A'->random = A->random->next.
// Pass 3 unzips the two lists and restores the original's next pointers.
class Solution {
public:
    Node* copyRandomList(Node* head) {
        if (!head) return nullptr;

        for (Node* p = head; p; ) {                       // 1. splice copies in
            Node* c = new Node(p->val);
            c->next = p->next;
            p->next = c;
            p = c->next;
        }
        for (Node* p = head; p; p = p->next->next)        // 2. randoms, one hop off the original's
            p->next->random = p->random ? p->random->next : nullptr;

        Node* copyHead = head->next;
        for (Node* p = head; p; ) {                       // 3. unzip, leaving the original intact
            Node* c = p->next;
            p->next = c->next;
            c->next = p->next ? p->next->next : nullptr;
            p = p->next;
        }
        return copyHead;
    }
};

// ===== Approach 2: map every old node to its copy. Time O(n), Space O(n). The one to reach for first.
// The whole difficulty is that random can point forward to a node you have not copied yet. A map from
// old node to new node removes the ordering problem entirely; the weave is that map made implicit.
// Written with operator[] so a missing key default-constructs to nullptr, which handles null randoms.
class SolutionMap {
public:
    Node* copyRandomList(Node* head) {
        unordered_map<Node*, Node*> clone;
        for (Node* p = head; p; p = p->next) clone[p] = new Node(p->val);
        for (Node* p = head; p; p = p->next) {
            clone[p]->next = clone[p->next];       // clone[nullptr] is nullptr, inserted on demand
            clone[p]->random = clone[p->random];
        }
        return clone[head];
    }
};

#ifndef LEETCODE_SUBMIT
// vals[i] is node i's value; rnd[i] is the index node i's random points at, or -1 for null.
static Node* build(const vector<int>& vals, const vector<int>& rnd) {
    int n = vals.size();
    if (!n) return nullptr;
    vector<Node*> nodes(n);
    for (int i = 0; i < n; ++i) nodes[i] = new Node(vals[i]);
    for (int i = 0; i < n; ++i) {
        nodes[i]->next = i + 1 < n ? nodes[i + 1] : nullptr;
        nodes[i]->random = rnd[i] < 0 ? nullptr : nodes[rnd[i]];
    }
    return nodes[0];
}

// Walks the copy WITHOUT ever dereferencing an original node: shape and randoms are resolved against
// the copy's own index map. Then it checks the copy shares no node with the original, and that the
// original still has exactly the shape it started with (the weave has to unzip cleanly).
static void checkCopy(Node* orig, Node* copy, const vector<int>& vals, const vector<int>& rnd) {
    size_t n = vals.size();
    vector<Node*> c;
    unordered_map<Node*, int> pos;
    for (Node* p = copy; p; p = p->next) {
        assert(c.size() <= n);                            // a cycle would spin here forever
        pos[p] = c.size();
        c.push_back(p);
    }
    assert(c.size() == n);

    set<Node*> origNodes;
    for (Node* p = orig; p; p = p->next) origNodes.insert(p);
    assert(origNodes.size() == n);

    for (size_t i = 0; i < n; ++i) {
        assert(!origNodes.count(c[i]));                   // deep copy: no shared nodes
        assert(c[i]->val == vals[i]);
        if (rnd[i] < 0) assert(c[i]->random == nullptr);
        else {
            assert(c[i]->random && pos.count(c[i]->random));   // random must land inside the copy
            assert(pos[c[i]->random] == rnd[i]);
        }
    }
    int i = 0;                                            // original unchanged
    for (Node* p = orig; p; p = p->next, ++i) {
        assert(p->val == vals[i]);
        assert((p->random == nullptr) == (rnd[i] < 0));
    }
    assert(i == (int)n);
}

static void run(const vector<int>& vals, const vector<int>& rnd) {
    Node* h = build(vals, rnd);
    checkCopy(h, Solution().copyRandomList(h), vals, rnd);
    checkCopy(h, SolutionMap().copyRandomList(h), vals, rnd);   // same list again: the weave must have
                                                               // left the original exactly as it was
}

int main() {
    run({7, 13, 11, 10, 1}, {-1, 0, 4, 2, 0});            // sample 1
    run({1, 2}, {1, 1});                                  // sample 2
    run({3, 3, 3}, {-1, 0, -1});                          // sample 3
    run({}, {});                                          // empty list
    run({1}, {0});                                        // single node pointing at itself
    run({1}, {-1});                                       // single node, null random
    run({5, 5, 5, 5}, {3, 2, 1, 0});                      // duplicate values, randoms crossing
    {                                                     // n at the stated limit, random targets
        int n = 1000;
        vector<int> vals(n), rnd(n);
        mt19937 rng(7);
        for (int i = 0; i < n; ++i) {
            vals[i] = (int)(rng() % 20001) - 10000;
            rnd[i] = (rng() % 4 == 0) ? -1 : (int)(rng() % n);
        }
        run(vals, rnd);
    }
    puts("copy-list-with-random-pointer: ok");
}
#endif
