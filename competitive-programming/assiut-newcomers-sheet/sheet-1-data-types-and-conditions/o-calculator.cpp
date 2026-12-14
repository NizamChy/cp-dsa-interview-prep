/*
 * Problem : Calculator (Sheet 1 O)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/O
 * Source  : Assiut newcomers Sheet #1 (data types, conditions)
 * Idea    : Parse "a op b" and switch on the operator.
 * Time    : O(1)
 * Tags    : conditions, switch
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{

    int a,b,ans;
    char s;
    cin>>a>>s>>b;

    switch(s)
    {
    case '+':
        cout<<a+b;
        break;
    case '-':
        cout<<a-b;
        break;
    case '*':
        cout<<a*b;
        break;
    case '/':
        cout<<a/b;
        break;

    }

}
