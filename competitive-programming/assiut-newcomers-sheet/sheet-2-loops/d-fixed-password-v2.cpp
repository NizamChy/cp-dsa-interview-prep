/*
 * Problem : Fixed Password (Sheet 2 D), second version
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/D
 * Source  : Assiut newcomers Sheet #2 (was URI-beginner-sheet/X.cpp)
 * Idea    : Same idea with a for(;;) loop.
 * Time    : O(input)
 * Tags    : loops
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int a;
    for(; 1;)
    {
        cin>>a;
        if(a==1999)
        {
            cout<<"Correct"<<endl;
            break;
        }
        else
            cout<<"Wrong"<<endl;
    }
}
