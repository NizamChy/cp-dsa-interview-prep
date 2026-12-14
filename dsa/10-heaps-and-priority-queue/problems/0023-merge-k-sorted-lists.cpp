/*
 * Problem : Merge k Sorted Lists (LeetCode 23)
 * Link    : https://leetcode.com/problems/merge-k-sorted-lists/
 * Pattern : Heaps (k-way merge)
 * Level   : Hard
 *
 * Task    : Combine k individually sorted linked lists into one sorted linked list.
 * Idea    : The smallest remaining element overall must be the head of one of the k lists, so
 *           keep just the k current heads in a min-heap. Pop the smallest, append it to the
 *           output, and push that node's successor. The heap never holds more than k nodes, so
 *           each of the N total nodes costs O(log k). Merging the lists one after another is
 *           O(N k); pairwise divide-and-conquer merging is also O(N log k) with O(1) extra space.
 * Time    : O(N log k)      Space : O(k)
 * Pitfalls: Skip empty lists (nullptr) when seeding the heap. The comparator for a min-heap
 *           must return a->val > b->val. Reuse the nodes; no need to allocate new ones.
 */
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x = 0, ListNode* n = nullptr) : val(x), next(n) {}
};

ListNode* buildList(const vector<int>& v) {
    ListNode dummy;
    ListNode* tail = &dummy;
    for (int x : v) { tail->next = new ListNode(x); tail = tail->next; }
    return dummy.next;
}

vector<int> toVec(ListNode* h) {
    vector<int> out;
    for (; h; h = h->next) out.push_back(h->val);
    return out;
}

class Solution {
public:
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        auto cmp = [](ListNode* a, ListNode* b) { return a->val > b->val; };
        priority_queue<ListNode*, vector<ListNode*>, decltype(cmp)> pq(cmp);
        for (ListNode* h : lists)
            if (h) pq.push(h);
        ListNode dummy;
        ListNode* tail = &dummy;
        while (!pq.empty()) {
            ListNode* n = pq.top();
            pq.pop();
            tail->next = n;
            tail = n;
            if (n->next) pq.push(n->next);
        }
        tail->next = nullptr;
        return dummy.next;
    }
};

int main() {
    Solution s;
    {
        vector<ListNode*> ls{buildList({1, 4, 5}), buildList({1, 3, 4}), buildList({2, 6})};
        assert((toVec(s.mergeKLists(ls)) == vector<int>{1, 1, 2, 3, 4, 4, 5, 6}));
    }
    {
        vector<ListNode*> ls;  // edge: no lists
        assert(s.mergeKLists(ls) == nullptr);
    }
    {
        vector<ListNode*> ls{nullptr};  // edge: one empty list
        assert(s.mergeKLists(ls) == nullptr);
    }
    {
        vector<ListNode*> ls{buildList({-1}), nullptr, buildList({-3, 5})};
        assert((toVec(s.mergeKLists(ls)) == vector<int>{-3, -1, 5}));
    }
    cout << "0023-merge-k-sorted-lists: OK\n";
}
