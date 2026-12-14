/*
 * Problem : Some Sums (Sheet 2 U; same task as AtCoder ABC083 B)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/U
 * Source  : Assiut newcomers Sheet #2 (was URI-beginner-sheet/S_2_U.cpp)
 * Idea    : Add every i in [1, N] whose digit sum is in [A, B].
 * Time    : O(N * digits)
 * Tags    : digits, brute force
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int l,a,b,sum=0;
    cin>>l>>a>>b;
    // FIX: the old double loop added b over and over and never looked at digit sums.
    // Task: add every i in [1, l] whose digit sum lies in [a, b].
    for(int i=1; i<=l; i++)
    {
        int ds=0;
        for(int x=i; x>0; x/=10)
            ds += x%10;
        if(ds>=a && ds<=b)
            sum+=i;
    }
    cout<<sum;
}
