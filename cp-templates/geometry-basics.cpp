/*
 * Template : 2D integer geometry basics
 *            cross / dot product, orientation, point on segment, segment intersection,
 *            polygon area (shoelace), convex hull (Andrew's monotone chain)
 *
 * Usage    : P a{x, y};  a + b, a - b, a * k, dot(a, b), cross(a, b), cross(o, a, b) = cross(a - o, b - o)
 *            orient(a, b, c)            -> +1 counter-clockwise (left turn), -1 clockwise, 0 collinear
 *            segIntersect(a, b, c, d)   -> do closed segments [a, b] and [c, d] share a point?
 *            area2(poly)                -> TWICE the signed area (positive for counter-clockwise)
 *            convexHull(pts)            -> hull in counter-clockwise order, starting at the lowest-left point,
 *                                          collinear boundary points removed, duplicates allowed in input
 * When     : Erect the Fence (LeetCode 587; keep collinear points by using `< 0` in the pops),
 *            Max Points on a Line (149), Valid Boomerang (1037), Convex Polygon (469).
 * Complexity: O(1) primitives; hull O(n log n).
 * Pitfalls : Use long long (cross of 1e9 coordinates fits: ~4e18 < 9.2e18). Avoid doubles when the input is
 *            integral. Degenerate hulls: 1 point -> {p}, all collinear -> the 2 extreme points.
 */
#include <bits/stdc++.h>
using namespace std;

struct P {
    long long x, y;
    P operator+(const P& o) const { return {x + o.x, y + o.y}; }
    P operator-(const P& o) const { return {x - o.x, y - o.y}; }
    P operator*(long long k) const { return {x * k, y * k}; }
    bool operator<(const P& o) const { return tie(x, y) < tie(o.x, o.y); }
    bool operator==(const P& o) const { return x == o.x && y == o.y; }
};

long long dot(const P& a, const P& b) { return a.x * b.x + a.y * b.y; }
long long cross(const P& a, const P& b) { return a.x * b.y - a.y * b.x; }
long long cross(const P& o, const P& a, const P& b) { return cross(a - o, b - o); }
int sgn(long long v) { return (v > 0) - (v < 0); }
int orient(const P& a, const P& b, const P& c) { return sgn(cross(a, b, c)); }

bool onSegment(const P& a, const P& b, const P& p) {
    return orient(a, b, p) == 0 && min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x) && min(a.y, b.y) <= p.y &&
           p.y <= max(a.y, b.y);
}

bool segIntersect(const P& a, const P& b, const P& c, const P& d) {
    int o1 = orient(a, b, c), o2 = orient(a, b, d), o3 = orient(c, d, a), o4 = orient(c, d, b);
    if (o1 * o2 < 0 && o3 * o4 < 0) return true;  // proper crossing
    return onSegment(a, b, c) || onSegment(a, b, d) || onSegment(c, d, a) || onSegment(c, d, b);
}

long long area2(const vector<P>& poly) {
    long long s = 0;
    int n = (int)poly.size();
    for (int i = 0; i < n; i++) s += cross(poly[i], poly[(i + 1) % n]);
    return s;
}

vector<P> convexHull(vector<P> pts) {
    sort(pts.begin(), pts.end());
    pts.erase(unique(pts.begin(), pts.end()), pts.end());
    int n = (int)pts.size();
    if (n <= 1) return pts;
    vector<P> h(2 * n);
    int k = 0;
    for (int i = 0; i < n; i++) {  // lower hull
        while (k >= 2 && cross(h[k - 2], h[k - 1], pts[i]) <= 0) k--;
        h[k++] = pts[i];
    }
    for (int i = n - 2, t = k + 1; i >= 0; i--) {  // upper hull
        while (k >= t && cross(h[k - 2], h[k - 1], pts[i]) <= 0) k--;
        h[k++] = pts[i];
    }
    h.resize(k - 1);  // last point equals the first
    return h;
}

// Reference for random tests: exact intersection test with rational parameters (segments non-degenerate).
bool segIntersectBrute(const P& a, const P& b, const P& c, const P& d) {
    P r = b - a, s = d - c;
    long long den = cross(r, s);
    if (den == 0) {
        if (cross(r, c - a) != 0) return false;  // parallel, different lines
        // collinear: compare projections on the dominant axis
        bool useX = r.x != 0;
        long long a1 = useX ? a.x : a.y, b1 = useX ? b.x : b.y, c1 = useX ? c.x : c.y, d1 = useX ? d.x : d.y;
        if (a1 > b1) swap(a1, b1);
        if (c1 > d1) swap(c1, d1);
        return max(a1, c1) <= min(b1, d1);
    }
    long long tn = cross(c - a, s), un = cross(c - a, r);
    if (den < 0) den = -den, tn = -tn, un = -un;
    return 0 <= tn && tn <= den && 0 <= un && un <= den;
}

int main() {
    // Primitives
    {
        P a{1, 2}, b{3, 4};
        assert(dot(a, b) == 11 && cross(a, b) == -2);
        assert(orient({0, 0}, {1, 0}, {0, 1}) == 1);
        assert(orient({0, 0}, {1, 0}, {0, -1}) == -1);
        assert(orient({0, 0}, {1, 1}, {5, 5}) == 0);
        assert((a + b == P{4, 6}) && (b - a == P{2, 2}) && (a * 3 == P{3, 6}));
    }
    // Segment intersection cases
    {
        assert(segIntersect({0, 0}, {4, 4}, {0, 4}, {4, 0}));    // X crossing
        assert(!segIntersect({0, 0}, {4, 0}, {0, 1}, {4, 1}));   // parallel
        assert(segIntersect({0, 0}, {4, 0}, {2, 0}, {6, 0}));    // collinear overlap
        assert(!segIntersect({0, 0}, {1, 0}, {2, 0}, {3, 0}));   // collinear disjoint
        assert(segIntersect({0, 0}, {2, 0}, {2, 0}, {3, 5}));    // touching at an endpoint
        assert(segIntersect({0, 0}, {4, 0}, {2, 0}, {2, 3}));    // T junction
        assert(!segIntersect({0, 0}, {4, 0}, {5, -1}, {5, 1}));  // line crosses, segment does not
    }
    // Hull and area
    {
        vector<P> pts{{0, 0}, {2, 0}, {2, 2}, {0, 2}, {1, 1}, {1, 0}, {0, 0}};
        vector<P> h = convexHull(pts);
        assert((h == vector<P>{{0, 0}, {2, 0}, {2, 2}, {0, 2}}));
        assert(area2(h) == 8);
        assert((convexHull({{5, 5}}) == vector<P>{{5, 5}}));
        assert((convexHull({{0, 0}, {1, 1}, {2, 2}, {3, 3}}) == vector<P>{{0, 0}, {3, 3}}));
        assert(area2({{0, 0}, {4, 0}, {0, 3}}) == 12);  // triangle area 6
    }
    mt19937 rng(1729);
    // Random segment tests
    for (int iter = 0; iter < 20000; iter++) {
        auto rp = [&]() { return P{(long long)(rng() % 7), (long long)(rng() % 7)}; };
        P a = rp(), b = rp(), c = rp(), d = rp();
        if (a == b || c == d) continue;
        assert(segIntersect(a, b, c, d) == segIntersectBrute(a, b, c, d));
    }
    // Random hulls: strictly convex, counter-clockwise, every point inside or on it, vertices from the input
    for (int iter = 0; iter < 500; iter++) {
        int n = rng() % 25 + 1;
        vector<P> pts(n);
        for (auto& p : pts) p = {(long long)(rng() % 11), (long long)(rng() % 11)};
        vector<P> h = convexHull(pts);
        int m = (int)h.size();
        for (const P& v : h) assert(find(pts.begin(), pts.end(), v) != pts.end());
        if (m >= 3) {
            for (int i = 0; i < m; i++) assert(cross(h[i], h[(i + 1) % m], h[(i + 2) % m]) > 0);
            for (const P& p : pts)
                for (int i = 0; i < m; i++) assert(cross(h[i], h[(i + 1) % m], p) >= 0);
        } else if (m == 2) {
            for (const P& p : pts) assert(onSegment(h[0], h[1], p));
        } else {
            for (const P& p : pts) assert(p == h[0]);
        }
    }
    cout << "geometry-basics: OK\n";
    return 0;
}
