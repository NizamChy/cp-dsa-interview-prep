/*
 * Problem : Coordinates of a Point (Sheet 1 Q)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/Q
 * Source  : Assiut newcomers Sheet #1 (data types, conditions)
 * Idea    : Origin, axis or quadrant from the signs of x and y.
 * Time    : O(1)
 * Tags    : conditions, geometry
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    double x,y;
    cin >>x >>y;

    if(x==0 &&  y==0)
    {
        cout<<"Origem";
    }
    else if(x>0 && y>0)
    {
        cout<<"Q1";
    }
    else if(x<0 && y>0)
    {
        cout<<"Q2";
    }
    else if(x<0 && y<0)
    {
        cout<<"Q3";
    }
    else if(x>0 && y<0)
    {
        cout<<"Q4";
    }
    else if(x>0 && y==0)
    {
        cout<<"Eixo X";
    }
    else if(x==0 && y>0)
    {
        cout<<"Eixo Y";
    }
    else if(x<0 && y==0)
    {
        cout<<"Eixo X";
    }
    else if(x==0 && y<0)
    {
        cout<<"Eixo Y";
    }


}
