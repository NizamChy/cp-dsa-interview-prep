/*
 * Problem : Cycle Hit (ABC211 B)
 * Link    : https://atcoder.jp/contests/abc211/tasks/abc211_b
 * Source  : AtCoder ABC 211 (was URI-beginner-sheet/At_B.cpp)
 * Idea    : All inputs are from {H, 2B, 3B, HR}, so Yes iff the four strings are distinct (set size 4).
 * Time    : O(1)
 * Tags    : implementation, set
 */
#include<bits/stdc++.h>
using namespace std;
int main()
{
    // FIX: `s != "3B" || s != "HR" || ...` is always true, and cnt was uninitialized.
    // Every input is one of the four labels, so the answer is Yes iff all four differ.
    string s;
    int i,cnt=0;
    set<string> seen;
    for(i=1; i<=4; i++)
    {
        cin>>s;
        seen.insert(s);
    }
    if(seen.size() != 4)
        cnt=1;
    if (cnt==1)
        cout << "No"<<endl;
    else
        cout<<"Yes"<<endl;

}


// string fixed_array[4]; //= {"3B", "HR", "2B", "H"};
//    int cnt=0;
//    cout << "Please enter something:\n";
//    string user_input;
//    for(int i =1; i<=4; i++)
//    {
//            cin >> user_input;
//    }
//
//    for (int i=0; i<4; i++)
//    {
//        if (user_input != "3B" || user_input != "HR" || user_input != "2B" || user_input != "H"  )
//        {
//            cnt=1;
//            //break;
//        }
////     else cnt=0;
////     break;
//
//
//    }
//    if (cnt==1)
//        cout << "No"<<endl;
//    else
//        cout<<"Yes"<<endl;
