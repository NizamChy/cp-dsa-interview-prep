/*
 * Problem : Print (Sheet 5 B)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223205/problem/B
 * Source  : Assiut newcomers Sheet #5 (functions)
 * Idea    : A function that prints 1..N separated by spaces.
 * Time    : O(n)
 * Tags    : functions
 */
//https://codeforces.com/group/MWSDmqGsZm/contest/223205/problem/B
#include <bits/stdc++.h>
using namespace std;
void print_out(int m)
{
    for(int i = 1; i <= m-1; i++)
        cout <<i<<" ";
    cout <<m;
}
int main()
{
    int n;
    //cout << "Enter a number: ";
    cin >> n;
    print_out(n);
}
