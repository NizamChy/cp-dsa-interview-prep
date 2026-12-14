/*
 * Problem : Sort String (Sheet 4 O)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219856/problem/O
 * Source  : Assiut newcomers Sheet #4 (strings)
 * Idea    : Exchange sort of the characters (O(n^2); the counting sort in o-sort-string-v2 is O(n)).
 * Time    : O(n^2)
 * Tags    : sorting, strings
 */
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
#define     all(x)     x.begin(), x.end()
#define     rall(x)    x.rbegin(), x.rend()

#define     in        insert
#define     pb       push_back
#define     ff         first
#define     ss       second
#define    mp      make_pair
#define     ub      upper_bound
#define     lb        lower_bound

#define       nl          cout << "\n"
#define     YES        cout << "YES\n"
#define     NO         cout << "NO\n"
#define     Yes         cout << "Yes\n"
#define      No         cout << "No\n"

#define max3(a,b,c) max(a,max(b,c))
#define max4(a,b,c,d) max(a,max(b,max(c,d)))
#define min3(a,b,c) min(a,min(b,c))
#define min4(a,b,c,d) min(a,min(b,min(c,d)))

#define tst int t;cin>>t;while(t--)
#define sp(y, x) fixed << setprecision(x) << y

#define power(a, b) (double)pow((double)a, (double)b)
#define gcd(a, b) __gcd(a, b)
#define PI 3.1415926535


#include<bits/stdc++.h>
using namespace std;
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    ll t;
    ll i, j,n,temp;
    cin>>t;
    char s[t];
    for(i=0; i<t; i++)
    {
        cin>>s[i];
    }

    for(i=0; i<t; i++)
    {
        for(j=i+1; j<t; j++)
        {
            if(s[i] > s[j])
            {
                temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }
    for(i=0; i<t; i++)
    {
        cout<<s[i];
    }


}














