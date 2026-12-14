/*
 * Problem : Fibonacci (Sheet 3 O), recursive version
 * Link    : https://codeforces.com/group/MWSDmqGsZm/contest/219774/problem/O
 * Source  : Assiut newcomers Sheet #3 (was newcomer-sheet-3/O-2.cpp)
 * Idea    : Prints the first n Fibonacci numbers with naive recursion (exponential; for learning only).
 * Time    : O(phi^n)
 * Tags    : recursion
 */
#include<bits/stdc++.h>
using namespace std;

int fib(int);
int main()
{
    int n, i=0, c;
    cin>>n;

   for(c=1; c<=n; c++)
    {
        cout<<fib(i)<<endl;
        i++;
   }
    return 0;
}

int fib(int n)
{
    if(n==0 || n == 1)
        return n;
    else
        return (fib(n-1) + fib(n-2));
}









