/*
 * Problem : Design Underground System (LeetCode 1396)
 * Link    : https://leetcode.com/problems/design-underground-system/
 * Pattern : Design (two hash maps, running aggregates)
 * Level   : Medium
 *
 * Task    : Record passengers checking in and out of stations and report the average travel
 *           time between an ordered pair of stations over all completed trips.
 * Idea    : Keeping every trip and averaging on demand makes queries O(trips). We only ever need
 *           the average, so keep a running (total time, trip count) per (from, to) route and
 *           divide at query time. A second map holds the open trip of each passenger (a person is
 *           in at most one trip at a time); check-out closes it and folds it into the aggregate.
 * Time    : O(1) average per call (plus string hashing)      Space : O(passengers + routes)
 * Pitfalls: Routes are directional (A->B differs from B->A); integer division - return double;
 *           a key built as from + "," + to needs a separator that cannot appear in names.
 */
#include <bits/stdc++.h>
using namespace std;

class UndergroundSystem {
    unordered_map<int, pair<string, int>> openTrips;           // id -> (station, time)
    unordered_map<string, pair<long long, int>> routeStats;    // "from,to" -> (total, count)

    static string routeKey(const string& from, const string& to) { return from + "," + to; }

public:
    UndergroundSystem() {}

    void checkIn(int id, string stationName, int t) { openTrips[id] = {stationName, t}; }

    void checkOut(int id, string stationName, int t) {
        auto it = openTrips.find(id);
        auto& stats = routeStats[routeKey(it->second.first, stationName)];
        stats.first += t - it->second.second;
        stats.second += 1;
        openTrips.erase(it);
    }

    double getAverageTime(string startStation, string endStation) {
        const auto& stats = routeStats[routeKey(startStation, endStation)];
        return static_cast<double>(stats.first) / stats.second;
    }
};

int main() {
    auto near = [](double a, double b) { return fabs(a - b) < 1e-9; };
    {
        UndergroundSystem u;
        u.checkIn(45, "Leyton", 3);
        u.checkIn(32, "Paradise", 8);
        u.checkIn(27, "Leyton", 10);
        u.checkOut(45, "Waterloo", 15);   // 12
        u.checkOut(27, "Waterloo", 20);   // 10
        u.checkOut(32, "Cambridge", 22);  // 14
        assert(near(u.getAverageTime("Paradise", "Cambridge"), 14.0));
        assert(near(u.getAverageTime("Leyton", "Waterloo"), 11.0));
        u.checkIn(10, "Leyton", 24);
        assert(near(u.getAverageTime("Leyton", "Waterloo"), 11.0));  // open trip does not count
        u.checkOut(10, "Waterloo", 38);   // 14
        assert(near(u.getAverageTime("Leyton", "Waterloo"), 12.0));
    }
    {   // directional routes; the same passenger travels twice
        UndergroundSystem u;
        u.checkIn(1, "A", 0);
        u.checkOut(1, "B", 5);
        u.checkIn(1, "B", 10);
        u.checkOut(1, "A", 30);
        assert(near(u.getAverageTime("A", "B"), 5.0));
        assert(near(u.getAverageTime("B", "A"), 20.0));
    }
    {   // edge: non-integer average
        UndergroundSystem u;
        u.checkIn(1, "X", 0);
        u.checkOut(1, "Y", 1);
        u.checkIn(2, "X", 0);
        u.checkOut(2, "Y", 2);
        assert(near(u.getAverageTime("X", "Y"), 1.5));
    }
    cout << "1396-design-underground-system: OK\n";
}
