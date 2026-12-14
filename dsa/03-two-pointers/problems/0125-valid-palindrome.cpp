/*
 * Problem : Valid Palindrome (LeetCode 125)
 * Link    : https://leetcode.com/problems/valid-palindrome/
 * Pattern : Two Pointers (opposite ends)
 * Level   : Easy
 *
 * Task    : Ignoring case and every character that is not a letter or digit, decide whether the
 *           string reads the same forwards and backwards.
 * Idea    : Building a cleaned copy and comparing it with its reverse works but costs O(n) memory.
 *           Instead keep one pointer at each end, skip characters that don't count, and compare the
 *           lower-cased pair. Why it works: a palindrome is exactly a string where the i-th kept
 *           character from the left equals the i-th kept character from the right, and the two
 *           pointers visit those pairs in order; one mismatch proves it is not a palindrome.
 * Time    : O(n)      Space : O(1)
 * Pitfalls: Digits count (so "0P" is false); an empty or all-punctuation string is a palindrome;
 *           pass unsigned char to isalnum/tolower (negative char is undefined behaviour).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool isPalindrome(string s) {
        int i = 0, j = (int)s.size() - 1;
        while (i < j) {
            unsigned char a = s[i], b = s[j];
            if (!isalnum(a)) { i++; continue; }
            if (!isalnum(b)) { j--; continue; }
            if (tolower(a) != tolower(b)) return false;
            i++;
            j--;
        }
        return true;
    }
};

int main() {
    Solution s;
    assert(s.isPalindrome("A man, a plan, a canal: Panama"));
    assert(!s.isPalindrome("race a car"));
    assert(s.isPalindrome(" "));        // edge: nothing left after cleaning
    assert(s.isPalindrome(""));
    assert(!s.isPalindrome("0P"));      // digits matter
    assert(s.isPalindrome("ab2BA"));
    cout << "0125-valid-palindrome: OK\n";
}
