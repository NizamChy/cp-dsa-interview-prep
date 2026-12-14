/*
 * Problem : Night at the Museum (CF 731A)
 * Link    : https://codeforces.com/problemset/problem/731/A
 * Source  : Bootcamp contest 2 (B_C2), problem O
 * Idea    : Each step costs min(d, 26 - d) rotations on the wheel.
 * Time    : O(n)
 * Tags    : strings, greedy
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    cin>>s;
    char last = 'a';
    long long rotation1, rotation2, sum=0;
    for(int i=0; i<s.size(); i++)
    {
        rotation1 = abs(s[i] - last);
        rotation2 = 26 - rotation1;

///        sum+=min(rotation1, rotation2);
             if(rotation1<=rotation2)
        {
            sum=sum+rotation1;
        }
        else
        {
            sum = sum+rotation2;
        }
        last = s[i];
    }
    cout<<sum<<endl;
}
