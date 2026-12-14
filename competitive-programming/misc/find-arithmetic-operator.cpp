/*
 * Problem : Find the arithmetic operator
 * Link    : -
 * Source  : Practice (was URI-beginner-sheet/try_hard.cpp)
 * Idea    : Try +, -, *, / on (a, b) = c and on a = (b, c); print the first that holds. The second (a+b)==c branch is a harmless duplicate.
 * Time    : O(1)
 * Tags    : conditions
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int a ,b , c;
    cin>>a>>b>>c;

    if((a+b)==c)
    {
        cout<<a<<"+"<<b<<"="<<c;
    }

    else if((a+b)==c)
    {
        cout<<a<<"+"<<b<<"="<<c;
    }

    else if((a-b)==c)
    {
        cout<<a<<"-"<<b<<"="<<c;
    }

    else if((a*b)==c)
    {
        cout<<a<<"*"<<b<<"="<<c;
    }

    else if(b!=0 && (a/b)==c) // FIX: guard division by zero
    {
        cout<<a<<"/"<<b<<"="<<c;
    }

    //

    else if(a==(b+c))
    {
        cout<<a<<"="<<b<<"+"<<c;
    }

    else if(a==(b-c))
    {
        cout<<a<<"="<<b<<"-"<<c;
    }

    else if(a==(b*c))
    {
        cout<<a<<"="<<b<<"*"<<c;
    }

    else if(c!=0 && a==(b/c)) // FIX: guard division by zero
    {
        cout<<a<<"="<<b<<"/"<<c;
    }


}
