/*
 * Problem : Float or int (Sheet 1 U)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/U
 * Source  : Assiut newcomers Sheet #1 (data types, conditions)
 * Idea    : Split into integer part and fraction; fraction == 0 means int.
 * Time    : O(1)
 * Tags    : data types
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    long long int a;
    double b,c;
    cin>>b;
    a=b;

    c=b-a;
    b=b-a;

    if(c==0)
    {
        cout<<"int " <<a;
    }
    else cout<<"float "<<a <<" "<<c;

}
