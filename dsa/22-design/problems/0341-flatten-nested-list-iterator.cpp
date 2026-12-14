/*
 * Problem : Flatten Nested List Iterator (LeetCode 341)
 * Link    : https://leetcode.com/problems/flatten-nested-list-iterator/
 * Pattern : Design (iterator with an explicit stack)
 * Level   : Medium
 *
 * Task    : Given a list whose elements are integers or further nested lists, build an iterator
 *           that yields all integers in left-to-right order via next() / hasNext().
 * Idea    : Flattening everything up front is simple but costs O(total) memory and time before
 *           the first next(). Lazily, keep a stack of (current, end) iterator pairs - the explicit
 *           version of the recursion's call stack. hasNext() advances until the top points at an
 *           integer: finished levels are popped, and a nested list pushes a new level. So the
 *           stack depth is the nesting depth, and each element is visited once overall.
 * Time    : O(1) amortized per call      Space : O(depth)
 * Pitfalls: Empty inner lists ([[]], [[], [[]]]) - hasNext() must skip them, so do the work in
 *           hasNext(), not in next(); calling hasNext() twice must not skip an element.
 */
#include <bits/stdc++.h>
using namespace std;

// LeetCode provides this interface; a minimal version so the file is self-contained.
class NestedInteger {
    bool isInt;
    int val;
    vector<NestedInteger> items;
public:
    explicit NestedInteger(int v) : isInt(true), val(v) {}
    explicit NestedInteger(vector<NestedInteger> l) : isInt(false), val(0), items(std::move(l)) {}
    bool isInteger() const { return isInt; }
    int getInteger() const { return val; }
    const vector<NestedInteger>& getList() const { return items; }
};

class NestedIterator {
    using It = vector<NestedInteger>::const_iterator;
    vector<pair<It, It>> st;  // (current, end) for each open level

public:
    NestedIterator(vector<NestedInteger>& nestedList) { st.emplace_back(nestedList.cbegin(), nestedList.cend()); }

    int next() {
        hasNext();
        int v = st.back().first->getInteger();
        ++st.back().first;
        return v;
    }

    bool hasNext() {
        while (!st.empty()) {
            It& cur = st.back().first;
            if (cur == st.back().second) { st.pop_back(); continue; }
            if (cur->isInteger()) return true;
            const vector<NestedInteger>& inner = cur->getList();
            ++cur;                                    // done with this element at this level
            st.emplace_back(inner.cbegin(), inner.cend());  // may reallocate: cur not used after
        }
        return false;
    }
};

static NestedInteger NI(int v) { return NestedInteger(v); }
static NestedInteger NL(vector<NestedInteger> v) { return NestedInteger(std::move(v)); }

static vector<int> drain(vector<NestedInteger>& input) {
    NestedIterator it(input);
    vector<int> out;
    while (it.hasNext()) out.push_back(it.next());
    return out;
}

int main() {
    {   // [[1,1],2,[1,1]]
        vector<NestedInteger> in{NL({NI(1), NI(1)}), NI(2), NL({NI(1), NI(1)})};
        assert((drain(in) == vector<int>{1, 1, 2, 1, 1}));
    }
    {   // [1,[4,[6]]]
        vector<NestedInteger> in{NI(1), NL({NI(4), NL({NI(6)})})};
        assert((drain(in) == vector<int>{1, 4, 6}));
    }
    {   // edge: only empty lists [[],[[]]]
        vector<NestedInteger> in{NL({}), NL({NL({})})};
        assert(drain(in).empty());
    }
    {   // edge: empty top-level list, and repeated hasNext() calls
        vector<NestedInteger> empty;
        assert(drain(empty).empty());
        vector<NestedInteger> in{NL({}), NI(7), NL({NL({}), NI(8)})};
        NestedIterator it(in);
        assert(it.hasNext() && it.hasNext());
        assert(it.next() == 7);
        assert(it.next() == 8);
        assert(!it.hasNext());
    }
    cout << "0341-flatten-nested-list-iterator: OK\n";
}
