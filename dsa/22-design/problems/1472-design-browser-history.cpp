/*
 * Problem : Design Browser History (LeetCode 1472)
 * Link    : https://leetcode.com/problems/design-browser-history/
 * Pattern : Design (array with a cursor and a logical end)
 * Level   : Medium
 *
 * Task    : Model one browser tab: visit a URL (which discards all forward history), go back up
 *           to k steps, go forward up to k steps; back/forward return the current URL.
 * Idea    : History is a line of pages with a cursor. Store it in a vector with `cur` (current
 *           index) and `last` (index of the last valid forward page). visit overwrites the slot
 *           after cur and sets last = cur, which drops forward history in O(1) without erasing;
 *           back/forward just clamp the cursor, so they are O(1) instead of O(k) with two stacks.
 * Time    : O(1) per operation (amortized for visit)      Space : O(number of visits)
 * Pitfalls: Forward history must be cut on visit even if stale entries remain in the vector;
 *           clamp steps at both ends.
 */
#include <bits/stdc++.h>
using namespace std;

class BrowserHistory {
    vector<string> pages;
    int cur = 0, last = 0;
public:
    BrowserHistory(string homepage) : pages{homepage} {}

    void visit(string url) {
        ++cur;
        if (cur < (int)pages.size()) pages[cur] = url;
        else pages.push_back(url);
        last = cur;
    }

    string back(int steps) {
        cur = max(0, cur - steps);
        return pages[cur];
    }

    string forward(int steps) {
        cur = min(last, cur + steps);
        return pages[cur];
    }
};

int main() {
    {
        BrowserHistory b("leetcode.com");
        b.visit("google.com");
        b.visit("facebook.com");
        b.visit("youtube.com");
        assert(b.back(1) == "facebook.com");
        assert(b.back(1) == "google.com");
        assert(b.forward(1) == "facebook.com");
        b.visit("linkedin.com");                    // drops youtube.com
        assert(b.forward(2) == "linkedin.com");
        assert(b.back(2) == "google.com");
        assert(b.back(7) == "leetcode.com");        // clamp at the start
    }
    {   // edge: only the homepage
        BrowserHistory b("home");
        assert(b.back(3) == "home");
        assert(b.forward(3) == "home");
    }
    {   // stale forward entries are never reachable
        BrowserHistory b("a");
        b.visit("b");
        b.visit("c");
        b.back(2);
        b.visit("x");
        assert(b.forward(5) == "x");
        assert(b.back(1) == "a");
    }
    cout << "1472-design-browser-history: OK\n";
}
