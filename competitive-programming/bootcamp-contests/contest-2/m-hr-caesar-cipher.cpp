/*
 * Problem : Caesar Cipher (HackerRank)
 * Link    : https://www.hackerrank.com/challenges/caesar-cipher-1/problem
 * Source  : Bootcamp contest 2 (C_2), problem M
 * Idea    : Rotate letters by k % 26 inside their own alphabet; keep other characters.
 * Time    : O(n)
 * Tags    : strings
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    char str[105]; // FIX: was str[100]; a 100-character input needs room for '\0'
    int i=0,n,len; // FIX: i was used uninitialized

    cin>>len;
    cin >> str;
    cin>>n;
    n=n % 26;

    // FIX: the old branches mixed upper/lower case (a lowercase letter that wrapped went into
    // the 'Z' branch) and str[i]+n could overflow a signed char. Rotate inside each alphabet.
    while(str[i] != '\0')
    {
        if (str[i] >= 'A' && str[i] <= 'Z')
        {
            str[i] = 'A' + (str[i] - 'A' + n) % 26;
        }
        else if (str[i] >= 'a' && str[i] <= 'z')
        {
            str[i] = 'a' + (str[i] - 'a' + n) % 26;
        }
        i++;
    }
    cout<<str<<endl;
}
