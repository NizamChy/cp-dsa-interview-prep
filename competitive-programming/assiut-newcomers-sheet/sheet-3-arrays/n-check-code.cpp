/*
 * Problem : Check Code (Sheet 3 N; same task as AtCoder ABC084 B)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/N
 * Source  : Assiut newcomers Sheet #3 (arrays)
 * Idea    : Valid iff length is A+B+1, s[A] == '-' and every other character is a digit.
 * Time    : O(A+B)
 * Tags    : strings
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    long long a, b, i,k=0;
    cin >> a >>b;

    string s;
    cin>>s;
    // FIX: the old loop answered Yes whenever some '-' was followed by a non-'-' character.
    // A valid code has length a+b+1, a '-' at index a, and digits everywhere else.
    k = ((long long)s.size() == a+b+1 && s[a] == '-');
    for(i=0; k==1 && i<(long long)s.size(); i++)
    {
        if(i != a && !isdigit((unsigned char)s[i]))
            k=0;
    }
    if(k==1)
    {
        cout<<"Yes";
    }
    else
        cout<<"No";
}
