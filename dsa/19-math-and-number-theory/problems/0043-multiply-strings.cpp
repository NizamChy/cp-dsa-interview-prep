/*
 * Problem : Multiply Strings (LeetCode 43)
 * Link    : https://leetcode.com/problems/multiply-strings/
 * Pattern : Math (grade-school multiplication)
 * Level   : Medium
 *
 * Task    : Multiply two non-negative integers given as decimal strings and return the product
 *           as a string, without converting them to built-in integers.
 * Idea    : The numbers can have 200 digits, so no built-in type fits. Digit i of a (from the
 *           left) times digit j of b contributes to product positions i + j and i + j + 1 of an
 *           array of length m + n (the product never has more digits). Go from the right,
 *           add each partial product into position i + j + 1, keep the units digit there and
 *           push the carry into i + j. Finally strip leading zeros.
 * Time    : O(m*n)      Space : O(m+n)
 * Pitfalls: Either factor "0" (answer "0", not "000"); carries larger than 9 in the scratch array.
 *           Follow-up: Karatsuba is O(n^1.585), FFT O(n log n).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    string multiply(string a, string b) {
        if (a == "0" || b == "0") return "0";
        int m = a.size(), n = b.size();
        vector<int> d(m + n, 0);
        for (int i = m - 1; i >= 0; --i)
            for (int j = n - 1; j >= 0; --j) {
                int p = (a[i] - '0') * (b[j] - '0') + d[i + j + 1];
                d[i + j + 1] = p % 10;
                d[i + j] += p / 10;
            }
        string res;
        for (int x : d)
            if (!(res.empty() && x == 0)) res.push_back(static_cast<char>('0' + x));
        return res;
    }
};

int main() {
    Solution s;
    assert(s.multiply("2", "3") == "6");
    assert(s.multiply("123", "456") == "56088");
    assert(s.multiply("0", "52") == "0");                 // edge
    assert(s.multiply("999", "999") == "998001");
    assert(s.multiply("123456789", "987654321") == "121932631112635269");
    cout << "0043-multiply-strings: OK\n";
}
