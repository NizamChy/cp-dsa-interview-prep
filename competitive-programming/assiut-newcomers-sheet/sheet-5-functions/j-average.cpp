/*
 * Problem : Average (Sheet 5 J)
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/223205/problem/J
 * Source  : Assiut newcomers Sheet #5 (functions)
 * Idea    : Mean of the array via a helper function.
 * Time    : O(n)
 * Tags    : functions
 */
#include<bits/stdc++.h>
using namespace std;

double meanAV(double b[], int x)
{
    double sum=0,mean;
    int a[1001];
    for(int i=0; i<x; i++)
    {
        sum += b[i];
    }
// return sum/x;
    mean =sum/x;
    return mean;
}

int main()
{
    int n;
    double avg;
    cin>>n;
    double ar[n];
    for(int i=0; i<n; i++)
    {
        cin>>ar[i];
    }
    avg = meanAV(ar, n);
    cout<<setprecision(7)<<avg<<endl;
}
