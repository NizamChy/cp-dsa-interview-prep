/*
 * Problem : Palindrome Linked List (LeetCode 234)
 * Link    : https://leetcode.com/problems/palindrome-linked-list/
 * Pattern : Linked List (find middle + reverse second half)
 * Level   : Easy
 *
 * Task    : Decide whether the values of a singly linked list read the same forwards and backwards,
 *           ideally with O(1) extra space.
 * Idea    : Copying values into an array (or pushing them on a stack) is O(n) space. We can't walk a
 *           singly linked list backwards, but we can make the second half point backwards: find the
 *           middle with slow/fast pointers, reverse the second half, then walk from both ends toward
 *           the middle comparing values. Finally reverse the second half again so the caller's list is
 *           left unchanged (an interviewer will ask about that side effect).
 * Time    : O(n)      Space : O(1)
 * Pitfalls: Odd length (the middle node needs no partner: compare only while the second half has
 *           nodes); restoring the list; single node and two nodes.
 */
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* nxt) : val(x), next(nxt) {}
};

class Solution {
    ListNode* reverseList(ListNode* head) {
        ListNode* prev = nullptr;
        while (head) {
            ListNode* nxt = head->next;
            head->next = prev;
            prev = head;
            head = nxt;
        }
        return prev;
    }

public:
    bool isPalindrome(ListNode* head) {
        if (!head || !head->next) return true;
        ListNode* slow = head;  // ends at the last node of the first half
        ListNode* fast = head;
        while (fast->next && fast->next->next) {
            slow = slow->next;
            fast = fast->next->next;
        }
        ListNode* secondHead = reverseList(slow->next);
        bool ok = true;
        for (ListNode *a = head, *b = secondHead; b; a = a->next, b = b->next)
            if (a->val != b->val) { ok = false; break; }
        slow->next = reverseList(secondHead);  // restore the original list
        return ok;
    }
};

ListNode* build(const vector<int>& v) {
    ListNode dummy;
    ListNode* tail = &dummy;
    for (int x : v) tail = tail->next = new ListNode(x);
    return dummy.next;
}

vector<int> toVector(ListNode* head) {
    vector<int> out;
    for (; head; head = head->next) out.push_back(head->val);
    return out;
}

int main() {
    Solution s;
    assert(s.isPalindrome(build({1, 2, 2, 1})));
    assert(!s.isPalindrome(build({1, 2})));
    assert(s.isPalindrome(build({1, 2, 3, 2, 1})));     // odd length
    assert(s.isPalindrome(build({7})));                 // edge: one node
    assert(s.isPalindrome(nullptr));                    // edge: empty
    assert(!s.isPalindrome(build({1, 2, 3, 1})));
    {
        ListNode* head = build({1, 2, 3, 2, 1});
        s.isPalindrome(head);
        assert((toVector(head) == vector<int>{1, 2, 3, 2, 1}));   // list restored
        ListNode* other = build({1, 2, 3, 4});
        s.isPalindrome(other);
        assert((toVector(other) == vector<int>{1, 2, 3, 4}));
    }
    cout << "0234-palindrome-linked-list: OK\n";
}
