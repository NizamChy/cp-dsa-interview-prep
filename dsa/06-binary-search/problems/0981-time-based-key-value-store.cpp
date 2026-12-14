/*
 * Problem : Time Based Key-Value Store (LeetCode 981)
 * Link    : https://leetcode.com/problems/time-based-key-value-store/
 * Pattern : Binary Search (upper_bound on timestamps)
 * Level   : Medium
 *
 * Task    : Store values for a key at given timestamps; a lookup at time t returns the value stored at
 *           the latest timestamp <= t for that key, or "" if there is none.
 * Idea    : Timestamps for set() calls arrive strictly increasing, so appending keeps each key's list
 *           sorted for free. A lookup is then "last element with time <= t" = one step before the first
 *           element with time > t, i.e. upper_bound minus one. Scanning the list would be O(k) per get.
 *           (A map<int, string> per key also works, with the same O(log k) cost but more memory.)
 * Time    : set O(1) amortized, get O(log k)      Space : O(total entries)
 * Pitfalls: t earlier than the first timestamp ("" not garbage); unknown key (use find, do not let
 *           operator[] insert empty lists); comparator argument order for upper_bound (value, element).
 */
#include <bits/stdc++.h>
using namespace std;

class TimeMap {
    unordered_map<string, vector<pair<int, string>>> store;  // key -> (timestamp, value), sorted by time

public:
    TimeMap() {}

    void set(string key, string value, int timestamp) {
        store[key].emplace_back(timestamp, move(value));
    }

    string get(string key, int timestamp) {
        auto found = store.find(key);
        if (found == store.end()) return "";
        const auto& entries = found->second;
        auto it = upper_bound(entries.begin(), entries.end(), timestamp,
                              [](int t, const pair<int, string>& e) { return t < e.first; });
        if (it == entries.begin()) return "";  // every stored time is later than timestamp
        return (it - 1)->second;
    }
};

int main() {
    {
        TimeMap tm;
        tm.set("foo", "bar", 1);
        assert(tm.get("foo", 1) == "bar");
        assert(tm.get("foo", 3) == "bar");      // latest time <= 3 is 1
        tm.set("foo", "bar2", 4);
        assert(tm.get("foo", 4) == "bar2");
        assert(tm.get("foo", 5) == "bar2");
        assert(tm.get("foo", 2) == "bar");
    }
    {
        TimeMap tm;
        tm.set("k", "v", 10);
        assert(tm.get("k", 9) == "");           // edge: before the first timestamp
        assert(tm.get("missing", 100) == "");   // edge: unknown key
    }
    {
        TimeMap tm;
        tm.set("a", "x", 1);
        tm.set("b", "y", 2);
        tm.set("a", "z", 3);
        assert(tm.get("a", 2) == "x" && tm.get("a", 3) == "z" && tm.get("b", 3) == "y");
    }
    cout << "0981-time-based-key-value-store: OK\n";
}
