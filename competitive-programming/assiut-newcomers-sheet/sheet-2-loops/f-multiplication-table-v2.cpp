/*
 * Problem : Multiplication table (Sheet 2 F), second version
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/F
 * Source  : Assiut newcomers Sheet #2 (was URI-beginner-sheet/E.cpp)
 * Idea    : Same table using long long.
 * Time    : O(1)
 * Tags    : loops
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    long long n;
    cin>>n;
    for(int i=1; i<=12; i++)
    {
        cout<<n<<" * "<<i<<" = "<<n*i<<endl;
    }
}
