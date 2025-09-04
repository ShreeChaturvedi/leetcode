// palindrome-linked-list | LC 234 | Easy | https://leetcode.com/problems/palindrome-linked-list/
// Approaches: 1) fast/slow to the middle, reverse the second half, compare, restore. O(n) time O(1) space <- primary
//             2) copy the values into a vector and use two pointers. O(n) time O(n) space
// The follow-up ("O(n) time and O(1) space") is the entire point; approach 2 is the warm-up.
// Up to 1e5 nodes, so a recursive solution risks blowing the stack.
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* n) : val(x), next(n) {}
};

// ===== Approach 1: reverse the second half in place. Time O(n), Space O(1). PRIMARY.
// After the fast/slow walk, slow is the head of the second half (its start for odd n is the middle
// node, which is harmless: a middle element never breaks a palindrome). Compare the two halves,
// then reverse the second half back so the caller's list is untouched.
class Solution {
public:
    bool isPalindrome(ListNode* head) {
        ListNode *slow = head, *fast = head;
        while (fast && fast->next) {           // slow ends at the middle
            slow = slow->next;
            fast = fast->next->next;
        }
        ListNode* second = reverse(slow);
        bool ok = true;
        for (ListNode *a = head, *b = second; b && ok; a = a->next, b = b->next)
            if (a->val != b->val) ok = false;
        reverse(second);                       // put the list back the way it came in
        return ok;
    }
private:
    static ListNode* reverse(ListNode* node) {
        ListNode* prev = nullptr;
        while (node) {
            ListNode* next = node->next;
            node->next = prev;
            prev = node;
            node = next;
        }
        return prev;
    }
};

// ===== Approach 2: values into a vector, then two pointers. Time O(n), Space O(n).
// The straightforward answer, and the one the follow-up asks you to beat.
class SolutionArray {
public:
    bool isPalindrome(ListNode* head) {
        vector<int> v;
        for (ListNode* p = head; p; p = p->next) v.push_back(p->val);
        for (int i = 0, j = (int)v.size() - 1; i < j; ++i, --j)
            if (v[i] != v[j]) return false;
        return true;
    }
};

#ifndef LEETCODE_SUBMIT
static ListNode* build(const vector<int>& vals) {
    ListNode dummy;
    ListNode* tail = &dummy;
    for (int v : vals) tail = tail->next = new ListNode(v);
    return dummy.next;
}
static vector<int> toVector(ListNode* head) {
    vector<int> v;
    for (ListNode* p = head; p; p = p->next) v.push_back(p->val);
    return v;
}
static void freeList(ListNode* head) {
    while (head) { ListNode* n = head->next; delete head; head = n; }
}
static void check(vector<int> vals, bool want) {
    ListNode* head = build(vals);
    assert(Solution().isPalindrome(head) == want);
    assert(toVector(head) == vals);            // approach 1 must leave the list as it found it
    assert(SolutionArray().isPalindrome(head) == want);
    freeList(head);
}
int main() {
    check({1, 2, 2, 1}, true);                 // sample 1, even length
    check({1, 2}, false);                      // sample 2
    check({1}, true);                          // single node, n at the lower bound
    check({1, 2, 1}, true);                    // odd length, the middle node is ignored
    check({1, 2, 3, 2, 1}, true);
    check({1, 0, 1, 0}, false);                // mismatch at the very ends
    check({1, 2, 3, 3, 2, 2}, false);          // mismatch only at the outermost pair
    check({7, 7, 7, 7, 7, 7}, true);           // all the same
    {                                          // 1e5 nodes, n at the stated limit
        vector<int> big(100000);
        for (int i = 0; i < 50000; ++i) big[i] = big[99999 - i] = i % 10;
        check(big, true);
        big[99999] = (big[99999] + 1) % 10;    // break the last element only
        check(big, false);
    }
    puts("palindrome-linked-list: ok");
}
#endif
