/*
 * Problem : Sum Digits (Sheet 3 K), second version
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/K
 * Source  : Assiut newcomers Sheet #3 (was newcomer-sheet-3/K3.cpp)
 * Idea    : Same as k-sum-digits, with extra comments.
 * Time    : O(n)
 * Tags    : strings, digits
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    long long sum =0, k, j, n;
    cin >> n;
    cin >>s;
    for(j=0; s[j]!='\0'; j++) //'\0' refers to the null character
    {
        k=s[j]-'0'; //'0'character value to converted string to integer
        sum = sum + k;
    }
    cout <<sum;
}
