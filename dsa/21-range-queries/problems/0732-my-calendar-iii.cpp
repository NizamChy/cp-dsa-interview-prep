/*
 * Problem : My Calendar III (LeetCode 732)
 * Link    : https://leetcode.com/problems/my-calendar-iii/
 * Pattern : Sweep line on a difference map / dynamic segment tree with lazy add
 * Level   : Hard
 *
 * Task    : Bookings [start, end) arrive one by one; after each, report the largest number of
 *           bookings that overlap at a single moment.
 * Idea    : The overlap count at time t is (#starts <= t) - (#ends <= t). Store +1 at start and
 *           -1 at end in an ordered map (a difference array over sparse coordinates) and sweep the
 *           map in order with a running sum; the max running sum is the answer. That is O(n) per
 *           booking - fine for 400 calls. For many calls use a dynamic (sparse) segment tree over
 *           [0, 1e9]: each booking is "add 1 on [start, end - 1]", and the root stores the max.
 *           Each node keeps max = its own pending add + max(children), so no push-down is needed.
 * Time    : map: O(n) per book; segment tree: O(log C) per book      Space : O(n) / O(n log C)
 * Pitfalls: End is exclusive (book end - 1 in the tree, and -1 at end in the map); [10, 20) and
 *           [20, 30) do not overlap; coordinates up to 1e9 rule out a plain array.
 */
#include <bits/stdc++.h>
using namespace std;

class MyCalendarThree {
    map<int, int> delta;  // time -> change in active bookings
public:
    MyCalendarThree() {}
    int book(int startTime, int endTime) {
        ++delta[startTime];
        --delta[endTime];
        int active = 0, best = 0;
        for (auto& [t, d] : delta) {
            active += d;
            best = max(best, active);
        }
        return best;
    }
};

class MyCalendarThreeSegTree {
    struct Node { int left = 0, right = 0, mx = 0, add = 0; };  // child index 0 = none
    vector<Node> t;
    static constexpr int LO = 0, HI = 1000000000;

    int newNode() { t.push_back(Node()); return (int)t.size() - 1; }

    void rangeAdd(int node, int nl, int nr, int ql, int qr) {
        if (qr < nl || nr < ql) return;
        if (ql <= nl && nr <= qr) { ++t[node].mx; ++t[node].add; return; }
        int mid = nl + (nr - nl) / 2;
        if (t[node].left == 0) { int c = newNode(); t[node].left = c; }
        if (t[node].right == 0) { int c = newNode(); t[node].right = c; }
        rangeAdd(t[node].left, nl, mid, ql, qr);
        rangeAdd(t[node].right, mid + 1, nr, ql, qr);
        t[node].mx = t[node].add + max(t[t[node].left].mx, t[t[node].right].mx);
    }

public:
    MyCalendarThreeSegTree() : t(2) {}  // t[0] = null sentinel, t[1] = root
    int book(int startTime, int endTime) {
        rangeAdd(1, LO, HI, startTime, endTime - 1);
        return t[1].mx;
    }
};

int main() {
    {
        MyCalendarThree c;
        assert(c.book(10, 20) == 1);
        assert(c.book(50, 60) == 1);
        assert(c.book(10, 40) == 2);
        assert(c.book(5, 15) == 3);
        assert(c.book(5, 10) == 3);
        assert(c.book(25, 55) == 3);
    }
    {
        MyCalendarThreeSegTree c;
        assert(c.book(10, 20) == 1);
        assert(c.book(50, 60) == 1);
        assert(c.book(10, 40) == 2);
        assert(c.book(5, 15) == 3);
        assert(c.book(5, 10) == 3);
        assert(c.book(25, 55) == 3);
    }
    {   // edge: touching intervals do not overlap; extreme coordinates
        MyCalendarThree a;
        MyCalendarThreeSegTree b;
        assert(a.book(10, 20) == 1 && b.book(10, 20) == 1);
        assert(a.book(20, 30) == 1 && b.book(20, 30) == 1);
        assert(a.book(0, 1000000000) == 2 && b.book(0, 1000000000) == 2);
    }
    {   // both implementations agree on random bookings
        mt19937 rng(3);
        MyCalendarThree a;
        MyCalendarThreeSegTree b;
        for (int i = 0; i < 300; ++i) {
            int s = rng() % 1000, e = s + 1 + rng() % 100;
            assert(a.book(s, e) == b.book(s, e));
        }
    }
    cout << "0732-my-calendar-iii: OK\n";
}
