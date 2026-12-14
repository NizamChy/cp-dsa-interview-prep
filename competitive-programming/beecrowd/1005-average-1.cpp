/*
 * Problem : Average 1 (beecrowd 1005)
 * Link    : https://judge.beecrowd.com/en/problems/view/1005
 * Source  : beecrowd (URI) beginner
 * Idea    : Weighted mean (3.5*A + 7.5*B) / 11 with 5 decimals.
 * Time    : O(1)
 * Tags    : beginner, io
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    double a, b, SOMA,avg;
    cin>>a >>b;
    SOMA = (a*3.5)+(b*7.5);
    avg= SOMA/(3.5+7.5);
    cout<<fixed;
    cout<<"MEDIA = "<<setprecision(5) <<avg<<endl;
}
