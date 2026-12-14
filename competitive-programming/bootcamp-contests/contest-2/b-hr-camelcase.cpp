/*
 * Problem : CamelCase (HackerRank)
 * Link    : https://www.hackerrank.com/challenges/camelcase/problem
 * Source  : Bootcamp contest 2 (C_2), problem B
 * Idea    : Words = 1 + number of uppercase letters.
 * Time    : O(n)
 * Tags    : strings
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    char str[100001];
    int count=1;
    cin >> str;
    int len = strlen(str); // FIX: strlen() in the loop condition made the loop O(n^2)
    for(int i=1; i<len; i++)
    {
        if(str[i]>='A' && str[i]<= 'Z' )
        {
            count++;
        }
    }
    cout<<count;
}

