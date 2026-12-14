/*
 * File  : 02-loops-and-arrays.cpp
 * Read  : ../02-cpp-basics.md, sections 3, 4 and 5
 * Shows : if / else, for, while, break, continue, nested loops,
 *         arrays, counting arrays, prefix sums, 2D arrays.
 */
#include <bits/stdc++.h>
using namespace std;

int globalArr[100];   // arrays declared OUTSIDE main start filled with 0

// if / else if / else: the first true condition wins.
string grade(int marks) {
    if (marks >= 80) return "A+";
    else if (marks >= 70) return "A";
    else if (marks >= 60) return "A-";
    else if (marks >= 50) return "B";
    else if (marks >= 40) return "C";
    else if (marks >= 33) return "D";
    else return "F";
}

// Codeforces 4A Watermelon: split w into two EVEN positive parts?
bool canSplit(int w) {
    return w % 2 == 0 && w > 2;
}

bool isEven(int x) {
    return x % 2 == 0;     // correct for negative numbers too
}

// Count digits; the "do-while" makes 0 count as 1 digit.
int countDigits(long long n) {
    int digits = 0;
    do {
        digits++;
        n /= 10;
    } while (n > 0);
    return digits;
}

int main() {
    // ---------------- if / else ----------------
    assert(grade(85) == "A+");
    assert(grade(80) == "A+");     // boundary: >= includes 80
    assert(grade(79) == "A");
    assert(grade(33) == "D");
    assert(grade(32) == "F");

    assert(canSplit(8));           // 2 + 6 or 4 + 4
    assert(!canSplit(2));          // 2 = 1 + 1, and 1 is odd
    assert(!canSplit(7));
    assert(canSplit(4));

    // Mistake: "x % 2 == 1" to test odd fails for negatives, because -3 % 2 == -1.
    assert(-3 % 2 == -1);
    assert(!isEven(-3) && isEven(-4));

    // ---------------- for loop ----------------
    int sum = 0;
    for (int i = 1; i <= 100; i++) sum += i;
    assert(sum == 5050);

    // ---------------- while loop: digit sum ----------------
    int num = 12345, digitSum = 0;
    while (num > 0) {
        digitSum += num % 10;   // last digit
        num /= 10;              // remove last digit
    }
    assert(digitSum == 15);
    assert(countDigits(12345) == 5);
    assert(countDigits(0) == 1);

    // ---------------- break and continue ----------------
    int firstMultiple = -1;
    for (int i = 51; i <= 100; i++) {
        if (i % 7 == 0) {
            firstMultiple = i;
            break;              // stop the loop right now
        }
    }
    assert(firstMultiple == 56);

    int oddSum = 0;
    for (int i = 1; i <= 10; i++) {
        if (i % 2 == 0) continue;   // skip even numbers, go to the next i
        oddSum += i;                // 1 + 3 + 5 + 7 + 9
    }
    assert(oddSum == 25);

    // ---------------- nested loops ----------------
    int pairs = 0;
    for (int i = 1; i <= 5; i++)
        for (int j = i + 1; j <= 5; j++)
            pairs++;                // every pair i < j from 1..5
    assert(pairs == 10);            // 5 * 4 / 2

    int tableSum = 0;
    for (int i = 1; i <= 3; i++)
        for (int j = 1; j <= 3; j++)
            tableSum += i * j;
    assert(tableSum == 36);         // (1 + 2 + 3) * (1 + 2 + 3)

    // CSES "Weird Algorithm" idea: n -> n/2 if even, 3n+1 if odd, until 1.
    long long n = 3;                // 3 10 5 16 8 4 2 1
    int length = 1;
    long long highest = n;
    while (n != 1) {
        if (n % 2 == 0) n /= 2;
        else n = 3 * n + 1;
        length++;
        highest = max(highest, n);
    }
    assert(length == 8 && highest == 16);

    // ---------------- arrays ----------------
    int arr[5] = {4, 1, 7, 3, 9};
    int total = 0, best = arr[0], worst = arr[0], bestIndex = 0;
    for (int i = 0; i < 5; i++) {        // valid indexes are 0..4, NOT 1..5
        total += arr[i];
        if (arr[i] > best) { best = arr[i]; bestIndex = i; }
        worst = min(worst, arr[i]);
    }
    assert(total == 24 && best == 9 && worst == 1 && bestIndex == 4);

    // Reverse in place with two indexes moving toward each other.
    for (int i = 0, j = 4; i < j; i++, j--) swap(arr[i], arr[j]);
    assert(arr[0] == 9 && arr[1] == 3 && arr[2] == 7 && arr[3] == 1 && arr[4] == 4);

    // Global arrays start at 0. Local arrays do NOT, unless you write = {}.
    assert(globalArr[50] == 0);
    int zeros[10] = {};
    assert(zeros[9] == 0);

    // Counting array: how many times does each value 0..9 appear?
    int values[6] = {3, 1, 3, 3, 2, 1};
    int freq[10] = {};
    for (int i = 0; i < 6; i++) freq[values[i]]++;
    assert(freq[3] == 3 && freq[1] == 2 && freq[2] == 1 && freq[0] == 0);

    // Prefix sums: pre[i] = a[0] + ... + a[i-1]. Then any range sum is one subtraction.
    int a[5] = {2, 4, 1, 5, 3};
    int pre[6] = {};
    for (int i = 0; i < 5; i++) pre[i + 1] = pre[i] + a[i];
    assert(pre[5] == 15);
    assert(pre[4] - pre[1] == 10);      // a[1] + a[2] + a[3] = 4 + 1 + 5

    // ---------------- 2D arrays ----------------
    // Codeforces 263A Beautiful Matrix: moves to bring the single 1 to the centre.
    int grid[5][5] = {};
    grid[1][4] = 1;
    int moves = -1;
    for (int r = 0; r < 5; r++)
        for (int c = 0; c < 5; c++)
            if (grid[r][c] == 1) moves = abs(r - 2) + abs(c - 2);
    assert(moves == 3);

    cout << "02-loops-and-arrays: OK\n";
    return 0;
}
