/*
 * Problem : Sort Numbers (Sheet 1 T)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/T
 * Source  : Assiut newcomers Sheet #1 (data types, conditions)
 * Idea    : Print the three numbers sorted, a blank line, then in input order.
 * Time    : O(1)
 * Tags    : sorting
 */
#include<bits/stdc++.h>
using namespace std;

int main()
{
    long long int a,b,c;
    cin>>a >>b >>c;
    // FIX: the old 12-branch if-chain missed the case a == c < b and printed nothing for it.
    // Sorting a copy of the three values covers every case.
    long long int v[3] = {a, b, c};
    sort(v, v+3);
    cout<<v[0]<<endl <<v[1] <<endl <<v[2];

    cout<<endl;
    cout<<endl<<a<<endl <<b <<endl <<c;
}
