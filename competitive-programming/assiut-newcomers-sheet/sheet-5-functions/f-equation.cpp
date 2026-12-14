/*
 * Problem : Equation (Sheet 5 F)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223205/problem/F
 * Source  : Assiut newcomers Sheet #5 (functions)
 * Idea    : Sums the even powers of x up to n with special cases; not re-checked against the statement.
 * Time    : O(n)
 * Tags    : functions, math
 */
#include<bits/stdc++.h>
using namespace std;
void eqn(int x, int n)
{
    int s=1,i;
    if(x==0 || n==0 || n==1 && x==1)
        cout<<"0"<<endl;
    else if(x==1 || n==2)
        cout<<"1"<<endl;
    else
    {
        for(i=0; i<=n; i++)
        {
            if(i%2==0)
            {
                s=s+pow(x, i);
            }
        }
        cout<<s;
    }
}
int main()
{
    int x,n;
    cin>>x>>n;

    eqn(x, n);
}




//#include<bits/stdc++.h>
//using namespace std;
//void eqn(int x, int n)
//{
//    int s=0;
//   // if(x==0 && n==0 || x==0 && n==1)
//    if(x==0 || n==0 || n==1 && x==1)
//        cout<<"0"<<endl;
//    else if(x==1 || n==2)
//        cout<<"1"<<endl;
//    else
//    {
//        for(int i=0; i<=n; i+=2)
//        {
//            s=s+pow(x, i);
//        }
//        cout<<s;
//    }
//}
//int main()
//{
//    int x,n;
//    cin>>x>>n;
//
//    eqn(x, n);
//}
