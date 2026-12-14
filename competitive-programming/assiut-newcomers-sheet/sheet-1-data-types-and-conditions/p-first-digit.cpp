/*
 * Problem : First digit ! (Sheet 1 P)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/P
 * Source  : Assiut newcomers Sheet #1 (data types, conditions)
 * Idea    : Divide by 10 until one digit is left, then test its parity.
 * Time    : O(digits)
 * Tags    : math
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n,first;
    cin >> n;
    first = n;
    while(first>=10)
    {
        first = first/10;
    }
   if(first%2==0)
   {
       cout<<"EVEN";
   }
   else
        cout<<"ODD";

}
