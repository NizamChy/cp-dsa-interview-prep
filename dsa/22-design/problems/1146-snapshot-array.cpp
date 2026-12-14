/*
 * Problem : Snapshot Array (LeetCode 1146)
 * Link    : https://leetcode.com/problems/snapshot-array/
 * Pattern : Design (per-index version history + binary search)
 * Level   : Medium
 *
 * Task    : An array (initially all 0) supports set(index, val), snap() which returns a new
 *           snapshot id, and get(index, snap_id) which returns the value at that index as of that
 *           snapshot.
 * Idea    : Copying the array on every snap is O(length) per snap - too slow and too big. Most
 *           indices do not change between snaps, so store only changes: for each index a list of
 *           (snap_id, value) pairs, sorted by snap_id because ids only grow. The value at snapshot
 *           s is the last entry with id <= s: binary search with upper_bound and step back one.
 *           Several sets inside the same snapshot overwrite the last entry instead of appending.
 * Time    : set O(1), snap O(1), get O(log changes)      Space : O(length + number of sets)
 * Pitfalls: Initial value 0 (seed each history with (0, 0)); get for a snapshot taken before any
 *           set; repeated set in one snapshot.
 */
#include <bits/stdc++.h>
using namespace std;

class SnapshotArray {
    vector<vector<pair<int, int>>> hist;  // index -> (snap id, value), ascending by snap id
    int snapId = 0;
public:
    SnapshotArray(int length) : hist(length, vector<pair<int, int>>(1, make_pair(0, 0))) {}

    void set(int index, int val) {
        auto& h = hist[index];
        if (h.back().first == snapId) h.back().second = val;
        else h.emplace_back(snapId, val);
    }

    int snap() { return snapId++; }

    int get(int index, int snap_id) {
        const auto& h = hist[index];
        auto it = upper_bound(h.begin(), h.end(), make_pair(snap_id, INT_MAX));
        --it;  // last entry with id <= snap_id; exists because of the (0, 0) seed
        return it->second;
    }
};

int main() {
    {
        SnapshotArray sa(3);
        sa.set(0, 5);
        assert(sa.snap() == 0);
        sa.set(0, 6);
        assert(sa.get(0, 0) == 5);
    }
    {
        SnapshotArray sa(2);
        assert(sa.get(1, 0) == 0);     // edge: never set
        sa.set(1, 4);
        sa.set(1, 9);                  // overwrite within snapshot 0
        assert(sa.snap() == 0);
        assert(sa.snap() == 1);        // no changes between snaps
        sa.set(1, 2);
        assert(sa.snap() == 2);
        assert(sa.get(1, 0) == 9);
        assert(sa.get(1, 1) == 9);
        assert(sa.get(1, 2) == 2);
        assert(sa.get(0, 2) == 0);
    }
    {   // edge: length 1, many snaps
        SnapshotArray sa(1);
        for (int i = 0; i < 10; ++i) { sa.set(0, i * i); assert(sa.snap() == i); }
        for (int i = 0; i < 10; ++i) assert(sa.get(0, i) == i * i);
    }
    cout << "1146-snapshot-array: OK\n";
}
