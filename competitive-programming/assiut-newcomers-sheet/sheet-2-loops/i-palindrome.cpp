/*
 * Problem : Palindrome (Sheet 2 I)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219432/problem/I
 * Source  : Assiut newcomers Sheet #2 (loops)
 * Idea    : Reverse the number digit by digit and compare with the original.
 * Time    : O(digits)
 * Tags    : math, palindrome
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    long long sum=0,num,r,temp; // FIX: reversing a 10-digit number overflowed int
    cin>>num;
    temp=num;

    while(temp!=0)
    {
        r = temp%10;
        sum=sum*10+r;
        temp=temp/10;
    }
    if(sum==num)
        cout<<sum <<endl<<"YES";
    else
        cout<<sum <<endl<<"NO";

}
