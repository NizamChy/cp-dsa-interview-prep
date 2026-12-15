/*
 * Problem : String Score (Sheet 4 R)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/R
 * Source  : Assiut newcomers Sheet #4 (strings)
 * Idea    : Treat the string as a queue: pop the current letter and apply it; Y pops the next letter and pushes it
 *           to the back, X drops it, Z divides (integer) and drops it only if it is V or W.
 * Time    : O(N)
 * Tags    : strings, simulation, queue
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    string s;
    cin >> n >> s;
    deque<char> q(s.begin(), s.end());
    long long score = 0;
    while (!q.empty()) {
        char c = q.front();
        q.pop_front();
        if (c == 'V') score += 5;
        else if (c == 'W') score += 2;
        else if (q.empty()) break;  // X / Y / Z at the end: ignored
        else if (c == 'X') q.pop_front();
        else if (c == 'Y') {
            char nx = q.front();
            q.pop_front();
            q.push_back(nx);
        } else {  // 'Z'
            if (q.front() == 'V') { score /= 5; q.pop_front(); }
            else if (q.front() == 'W') { score /= 2; q.pop_front(); }
        }
    }
    cout << score << '\n';
    return 0;
}
