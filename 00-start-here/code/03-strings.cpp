/*
 * File  : 03-strings.cpp
 * Read  : ../02-cpp-basics.md, section 6
 * Shows : std::string basics, comparing, substr/find, counting letters,
 *         and small versions of classic Codeforces string problems.
 */
#include <bits/stdc++.h>
using namespace std;

string toLowerAll(string s) {          // takes a COPY, so the caller's string is safe
    for (char& ch : s) ch = tolower(ch);
    return s;
}

// Codeforces 112A Petya and Strings: compare ignoring case -> -1, 0 or 1.
int petya(const string& a, const string& b) {
    string x = toLowerAll(a), y = toLowerAll(b);
    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}

// Codeforces 71A Way Too Long Words.
string abbreviate(const string& w) {
    if (w.size() <= 10) return w;
    return w[0] + to_string(w.size() - 2) + w.back();
}

// Codeforces 281A Word Capitalization.
string capitalize(string w) {
    w[0] = toupper(w[0]);
    return w;
}

bool isPalindrome(const string& s) {
    string r = s;
    reverse(r.begin(), r.end());
    return r == s;
}

// Codeforces 520A Pangram: does the text use all 26 letters?
bool isPangram(const string& s) {
    bool seen[26] = {};
    for (char ch : s) seen[tolower(ch) - 'a'] = true;
    for (int i = 0; i < 26; i++)
        if (!seen[i]) return false;
    return true;
}

int main() {
    // ---------------- basics ----------------
    string s = "hello";
    assert(s.size() == 5 && s.length() == 5);
    assert(s[0] == 'h' && s.back() == 'o');
    s += " world";                          // join (concatenate)
    assert(s == "hello world");
    assert(s.substr(6) == "world");         // from index 6 to the end
    assert(s.substr(0, 4) == "hell");       // start 0, length 4 (NOT end index 4)
    assert(s.find("wor") == 6);
    assert(s.find("xyz") == string::npos);  // npos means "not found"

    // ---------------- comparing ----------------
    assert(string("apple") < string("banana"));
    assert(string("app") < string("apple"));    // a prefix comes first
    assert(string("Zebra") < string("apple"));  // 'Z' (90) < 'a' (97): uppercase first!
    assert(string("10") < string("9"));         // strings compare letter by letter, not as numbers

    assert(petya("aaaa", "aaaA") == 0);
    assert(petya("abs", "Abz") == -1);
    assert(petya("abcdefg", "AbCdEfF") == 1);

    // ---------------- building strings ----------------
    assert(abbreviate("word") == "word");
    assert(abbreviate("localization") == "l10n");
    assert(abbreviate("internationalization") == "i18n");
    assert(abbreviate("pneumonoultramicroscopicsilicovolcanoconiosis") == "p43s");

    assert(capitalize("konjac") == "Konjac");
    assert(capitalize("ApPLe") == "ApPLe");

    assert(isPalindrome("racecar"));
    assert(!isPalindrome("abca"));

    // ---------------- counting characters ----------------
    string word = "programming";
    int vowels = 0;
    for (char ch : word)
        if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') vowels++;
    assert(vowels == 3);                    // o, a, i

    int cnt[26] = {};
    for (char ch : string("banana")) cnt[ch - 'a']++;   // only safe for lowercase letters
    assert(cnt['a' - 'a'] == 3 && cnt['b' - 'a'] == 1 && cnt['n' - 'a'] == 2);

    assert(isPangram("TheQuickBrownFoxJumpsOverTheLazyDog"));
    assert(!isPangram("toosmallword"));

    // ---------------- conversions and helpers ----------------
    assert(stoi("123") + 1 == 124);         // text -> number
    assert(stoll("10000000000") == 10000000000LL);
    assert(to_string(45) + "6" == "456");   // number -> text
    assert(string(3, 'x') == "xxx");

    string t = "dcba";
    sort(t.begin(), t.end());
    assert(t == "abcd");

    // Split a line into words with a stringstream (extra spaces are skipped).
    istringstream words("the quick  brown fox");
    string w;
    int wordCount = 0;
    while (words >> w) wordCount++;
    assert(wordCount == 4);

    cout << "03-strings: OK\n";
    return 0;
}
