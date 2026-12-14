/*
 * Problem : Shape1 (Sheet 2 P), second version
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/P
 * Source  : Assiut newcomers Sheet #2 (was URI-beginner-sheet/k.cpp; same output as p-shape1)
 * Idea    : Decreasing star triangle.
 * Time    : O(n^2)
 * Tags    : patterns, nested loops
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin>>n;
    for(int i=n; i>=1; i--)
    {
        for(int j=1; j<=i; j++)
        {
            cout<<"*";
        }
        cout<<endl;
    }
}
