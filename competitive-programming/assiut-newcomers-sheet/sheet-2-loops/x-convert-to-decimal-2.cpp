/*
 * Problem : Convert To Decimal 2 (Sheet 2 X), work in progress
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/X
 * Source  : Assiut newcomers Sheet #2 (loops)
 * Idea    : Practice step: print n in binary and count its 1-bits (prints prompts, so not a judge submission).
 * Time    : O(log n)
 * Tags    : binary, bits
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int a[32],n, i, count1=0; // FIX: a[10] overflowed for n >= 1024; count1 was uninitialized
    cout<<"Enter the number to convert : ";
    cin>>n;

    for(i=0; n>0; i++)
    {
        a[i] = n % 2;
        n = n / 2;
    }
    cout<<"Binary of the given number : ";
    for(i = i-1; i>=0; i--)
    {
        cout<<a[i];
        if(a[i] == 1)
            count1++; // FIX: count the 1-bits here; the old while(a[i]>0) loop read a[-1] and never ended
    }
    cout<<endl;
    cout<<count1;

}
