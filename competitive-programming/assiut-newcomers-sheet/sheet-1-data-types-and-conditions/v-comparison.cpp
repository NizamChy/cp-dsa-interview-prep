/*
 * Problem : Comparison (Sheet 1 V)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/V
 * Source  : Assiut newcomers Sheet #1 (data types, conditions)
 * Idea    : Evaluate "a op b" for <, >, = and print Right / Wrong.
 * Time    : O(1)
 * Tags    : conditions
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int a,b;
    char s;
    cin>>a >>s >>b;

    switch(s)
    {
    case '>':
        if(a>b)
            cout<<"Right";
        else cout<<"Wrong";
        break;
    case '<':
        if(a<b)
            cout<<"Right";
        else cout<<"Wrong";
        break;

    case '=':
        if(a==b)
            cout<<"Right";
        else cout<<"Wrong";
        break;

    }
}
