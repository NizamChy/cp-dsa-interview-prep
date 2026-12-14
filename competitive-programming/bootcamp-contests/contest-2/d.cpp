/*
 * Problem : Bootcamp contest 2, problem D (original problem not identified)
 * Link    : -
 * Source  : Bootcamp contest 2 (C_2), problem D
 * Idea    : Caesar-shift an uppercase string by n (wrapping after Z).
 * Time    : O(n)
 * Tags    : strings
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    char str[10001],p;
    int i=0,n; // FIX: i was used uninitialized
    cin>>n;
    cin >> str;
    n %= 26; // FIX: shifts of 26 or more ran past 'Z'

    while(str[i] != '\0')
    {
        if(str[i]+n<='Z')
        {
          str[i]=str[i]+n;
        }
        else if(str[i]+n>'Z')
        {
            int x = (str[i]+n)-'Z';
            str[i]='A'+(x-1);
        }

        i++;
    }

    cout<<str;
}

