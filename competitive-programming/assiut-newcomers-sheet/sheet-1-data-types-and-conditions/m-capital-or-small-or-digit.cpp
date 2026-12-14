/*
 * Problem : Capital or Small or Digit (Sheet 1 M)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219158/problem/M
 * Source  : Assiut newcomers Sheet #1 (data types, conditions)
 * Idea    : Classify one character by its ASCII range.
 * Time    : O(1)
 * Tags    : ascii, conditions
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    char ch[2] = {0, 0};
    int i,capital,small,digit;
    i=capital=small=digit=0;
    cin>>ch[0]; // FIX: gets() was removed from C++ (C++14); read the single character with cin

        if(ch[i]>=65  &&  ch[i]<=90)
            cout<<"ALPHA"<<endl<<"IS CAPITAL";
        else if(ch[i]>=97  &&  ch[i]<=122)
            cout<<"ALPHA"<<endl<<"IS SMALL";
         else if(ch[i]>=48 &&  ch[i]<=57)
            cout<<"IS DIGIT";

}
