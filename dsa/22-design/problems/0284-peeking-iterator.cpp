/*
 * Problem : Peeking Iterator (LeetCode 284)
 * Link    : https://leetcode.com/problems/peeking-iterator/
 * Pattern : Design (iterator adapter with a one-element buffer)
 * Level   : Medium
 *
 * Task    : Wrap an iterator that only offers next() and hasNext() so it also supports peek():
 *           look at the upcoming element without consuming it.
 * Idea    : The underlying iterator cannot un-read, so read one element ahead and cache it.
 *           peek() fills the cache if empty and returns it; next() returns the cached value if
 *           present (clearing the cache), otherwise reads from the base; hasNext() is true if the
 *           cache is full or the base has more. Every element is read from the base exactly once.
 * Time    : O(1) per call      Space : O(1)
 * Pitfalls: hasNext() must count the cached element; peek() twice must not advance; calling
 *           peek() on an exhausted iterator is undefined in the problem (guard in real code).
 *           Follow-up "generic": template the class on the element type.
 */
#include <bits/stdc++.h>
using namespace std;

// LeetCode's provided base class, re-created minimally so the file is self-contained.
class Iterator {
    const vector<int>* nums;
    size_t idx = 0;
public:
    Iterator(const vector<int>& v) : nums(&v) {}
    int next() { return (*nums)[idx++]; }
    bool hasNext() const { return idx < nums->size(); }
};

class PeekingIterator : public Iterator {
    bool hasPeeked = false;
    int peeked = 0;
public:
    PeekingIterator(const vector<int>& nums) : Iterator(nums) {}

    int peek() {
        if (!hasPeeked) {
            peeked = Iterator::next();
            hasPeeked = true;
        }
        return peeked;
    }

    int next() {
        if (hasPeeked) {
            hasPeeked = false;
            return peeked;
        }
        return Iterator::next();
    }

    bool hasNext() const { return hasPeeked || Iterator::hasNext(); }
};

int main() {
    {
        vector<int> v{1, 2, 3};
        PeekingIterator it(v);
        assert(it.next() == 1);
        assert(it.peek() == 2);
        assert(it.peek() == 2);        // peeking twice does not advance
        assert(it.next() == 2);
        assert(it.next() == 3);
        assert(!it.hasNext());
    }
    {   // edge: empty input
        vector<int> v;
        PeekingIterator it(v);
        assert(!it.hasNext());
    }
    {   // peek the last element: hasNext stays true until it is consumed
        vector<int> v{42};
        PeekingIterator it(v);
        assert(it.peek() == 42);
        assert(it.hasNext());
        assert(it.next() == 42);
        assert(!it.hasNext());
    }
    cout << "0284-peeking-iterator: OK\n";
}
