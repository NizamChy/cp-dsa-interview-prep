/*
 * Problem : Fixed Password (Sheet 2 D)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/D
 * Source  : Assiut newcomers Sheet #2 (loops)
 * Idea    : Read until 1999, printing Wrong before it and Correct at it.
 * Time    : O(input)
 * Tags    : loops
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int x;
    while(1)
    {
        cin>>x;
        if(x==1999)
        {
            cout<<"Correct"<<endl;
            break;
        }

        else
            cout<<"Wrong"<<endl;
    }

}
