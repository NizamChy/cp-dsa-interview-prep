/*
 * Problem : Towers of Hanoi (C)
 * Link    : -
 * Source  : Algorithm practice (was ds-algorithm/TowersOfHanoi.c)
 * Idea    : Move n-1 discs to the spare peg, move the largest, move n-1 back on top (plain recursion, no explicit stack).
 * Time    : O(2^n)
 * Tags    : recursion
 */
/*
        C program to implement the Towers of Hanoi by using stack.
*/
#include<stdio.h>
void TOH(int n,char x,char y,char z)
{
    if(n>0)
    {
        TOH(n-1,x,z,y);
        printf("\n%c to %c",x,y);
        TOH(n-1,z,y,x);
    }
}
int main()
{
    int n=3;
    TOH(n,'A','B','C');
}

