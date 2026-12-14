/*
 * Problem : Boy or Girl (CF 236A)
 * Link    : https://codeforces.com/problemset/problem/236/A
 * Source  : Bootcamp contest 2 (B_C2), problem H
 * Idea    : Sort the name, count distinct letters, decide by parity.
 * Time    : O(n^2), n <= 100
 * Tags    : strings
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    cin>>s;
    int temp,count=0;
    //sort(s.begin().s.end());
    for(int i = 0; i<s.size();  i++)
    {
        for(int j = i+1; j<s.size(); j++)
        {
            if(s[i] > s[j])
            {
                temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }
    //cout<<s<<endl;
    for(int i=0; i<s.size(); i++)
    {
        if(s[i] != s[i+1])
        {
            count++;
        }
    }
    if(count%2==0)
    cout<<"CHAT WITH HER!"<<endl;
    else
        cout<<"IGNORE HIM!"<<endl;

}
