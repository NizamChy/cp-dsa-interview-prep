/*
 * Problem : Fox And Snake (CF 510A)
 * Link    : https://codeforces.com/problemset/problem/510/A
 * Source  : Codeforces problemset
 * Idea    : Odd rows full of '#', even rows alternate a single '#' at the right / left end.
 * Time    : O(n*m)
 * Tags    : implementation
 */
/*
#######
......#
#######
#......
#######
......#
#######
*/
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

int main()
{
    int r,c;
    cin>>r>>c;
    for(int i=1; i<=r; i++)
    {
        for(int j=1; j<=c; j++)
        {
            if(i%4 == 0 )
            {

                if(j==1)
                {
                    cout<<"#";
                }
                else
                    cout<<".";
            }
            else if(i%4 == 2)
            {
                if(j==c)
                    cout<<"#";
                else
                    cout<<".";
            }
            else
                cout<<"#";
        }
        cout<<endl;
    }

}
