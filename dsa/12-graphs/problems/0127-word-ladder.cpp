/*
 * Problem : Word Ladder (LeetCode 127)
 * Link    : https://leetcode.com/problems/word-ladder/
 * Pattern : Graphs (BFS shortest path on an implicit graph)
 * Level   : Hard
 *
 * Task    : Transform beginWord into endWord by changing one letter at a time, each intermediate
 *           word being in the list. Return the number of words in the shortest such sequence,
 *           or 0 if impossible.
 * Idea    : Words are nodes; two words are adjacent if they differ in exactly one position. All
 *           edges have the same cost, so BFS finds the shortest sequence: it explores words in
 *           order of distance from beginWord, so the first time endWord is reached is optimal.
 *           Do not build the graph by comparing all pairs (O(N^2 * L)); instead generate the
 *           25*L possible one-letter changes of a word and look them up in a hash set. Erasing a
 *           word from the set when it is enqueued doubles as the visited mark.
 *           Faster in practice: bidirectional BFS, always expanding the smaller frontier.
 * Time    : O(N * L * 26) lookups, each O(L) to hash      Space : O(N * L)
 * Pitfalls: The answer counts words, not edges (begin and end included). endWord must be in
 *           the list. beginWord need not be in the list.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> dict(wordList.begin(), wordList.end());
        if (!dict.count(endWord)) return 0;
        queue<string> q;
        q.push(beginWord);
        dict.erase(beginWord);
        int steps = 1;  // words in the sequence so far
        while (!q.empty()) {
            for (int k = (int)q.size(); k > 0; --k) {
                string w = q.front();
                q.pop();
                if (w == endWord) return steps;
                for (size_t i = 0; i < w.size(); ++i) {
                    char orig = w[i];
                    for (char ch = 'a'; ch <= 'z'; ++ch) {
                        if (ch == orig) continue;
                        w[i] = ch;
                        if (dict.erase(w)) q.push(w);  // erase == mark visited
                    }
                    w[i] = orig;
                }
            }
            ++steps;
        }
        return 0;
    }
};

int main() {
    Solution s;
    { vector<string> w{"hot", "dot", "dog", "lot", "log", "cog"}; assert(s.ladderLength("hit", "cog", w) == 5); }
    { vector<string> w{"hot", "dot", "dog", "lot", "log"}; assert(s.ladderLength("hit", "cog", w) == 0); }  // end missing
    { vector<string> w{"a", "b", "c"}; assert(s.ladderLength("a", "c", w) == 2); }  // edge: one letter
    { vector<string> w{"hot", "dog"}; assert(s.ladderLength("hot", "dog", w) == 0); }  // no bridge word
    cout << "0127-word-ladder: OK\n";
}
