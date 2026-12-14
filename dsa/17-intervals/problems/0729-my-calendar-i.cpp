/*
 * Problem : My Calendar I (LeetCode 729)
 * Link    : https://leetcode.com/problems/my-calendar-i/
 * Pattern : Intervals / ordered map (balanced BST)
 * Level   : Medium
 *
 * Task    : Design a calendar that accepts half-open bookings [start, end) only if they don't overlap any
 *           accepted booking; book() returns whether it was accepted.
 * Idea    : Accepted bookings are disjoint, so stored in a map start -> end they are also sorted by end.
 *           Only two neighbours can conflict: the first booking starting at or after `start` (it must
 *           start >= end) and the one just before it (it must end <= start). lower_bound finds both in
 *           O(log n). A plain list scan is O(n) per booking, O(n^2) total.
 * Time    : O(log n) per book      Space : O(n)
 * Pitfalls: Half-open: [10,20) and [20,30) do NOT overlap. Check the predecessor via prev() only when
 *           the iterator isn't begin().
 */
#include <bits/stdc++.h>
using namespace std;

class MyCalendar {
    map<int, int> booked;  // start -> end, disjoint intervals

public:
    MyCalendar() {}

    bool book(int startTime, int endTime) {
        auto it = booked.lower_bound(startTime);                       // first start >= startTime
        if (it != booked.end() && it->first < endTime) return false;    // next booking starts too early
        if (it != booked.begin() && std::prev(it)->second > startTime) return false;  // previous ends too late
        booked[startTime] = endTime;
        return true;
    }
};

int main() {
    {
        MyCalendar cal;
        assert(cal.book(10, 20));
        assert(!cal.book(15, 25));  // overlaps [10,20)
        assert(cal.book(20, 30));   // touching is fine (half-open)
    }
    {
        MyCalendar cal;
        assert(cal.book(5, 10));
        assert(!cal.book(5, 6));    // same start
        assert(!cal.book(1, 6));    // runs into [5,10)
        assert(cal.book(1, 5));     // fits just before
        assert(!cal.book(0, 100));  // covers everything
        assert(cal.book(10, 11));
    }
    {
        MyCalendar cal;
        assert(cal.book(0, 1));     // edge: unit-length booking on an empty calendar
        assert(!cal.book(0, 1));    // exact duplicate
    }
    cout << "0729-my-calendar-i: OK\n";
}
