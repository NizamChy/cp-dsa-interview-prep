/*
 * Problem : Area of a Circle (beecrowd 1002)
 * Link    : https://judge.beecrowd.com/en/problems/view/1002
 * Source  : beecrowd (URI) beginner
 * Idea    : A = 3.14159 * R^2, printed with 4 decimals.
 * Time    : O(1)
 * Tags    : beginner, io
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    double pi=3.14159, r, a;
    cin>>r;
    a = pi*r*r;
    cout<<fixed;
    cout<<"A="<<setprecision(4)<<a<<endl;

}
