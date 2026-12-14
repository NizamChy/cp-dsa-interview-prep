/*
 * Problem : Text Justification (LeetCode 68)
 * Link    : https://leetcode.com/problems/text-justification/
 * Pattern : Strings (greedy line packing + simulation)
 * Level   : Hard
 *
 * Task    : Lay out words in lines of exactly maxWidth characters: pack greedily, spread the
 *           spaces as evenly as possible with extra spaces going to the leftmost gaps, and make
 *           the last line (and any one-word line) left-aligned and padded on the right.
 * Idea    : Greedy packing is optimal here because the format is fixed (no cost function): a word
 *           fits on the current line iff sum(word lengths) + (number of gaps) <= maxWidth. For a
 *           full line, total spaces = maxWidth - letters, split over g gaps: each gets
 *           spaces / g and the first spaces % g gaps get one more. That is exactly "as even as
 *           possible, left gets more".
 * Time    : O(total characters)      Space : O(output)
 * Pitfalls: One-word lines (no gaps: divide by zero); last line rules; words exactly maxWidth.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<string> fullJustify(vector<string>& words, int maxWidth) {
        vector<string> res;
        int n = words.size();
        for (int i = 0; i < n;) {
            int j = i, letters = 0;
            while (j < n && letters + (int)words[j].size() + (j - i) <= maxWidth) {
                letters += words[j].size();
                ++j;
            }
            int gaps = j - i - 1;
            string line;
            if (j == n || gaps == 0) {  // last line or single word: left-justify
                for (int k = i; k < j; ++k) {
                    if (k > i) line += ' ';
                    line += words[k];
                }
                line += string(maxWidth - line.size(), ' ');
            } else {
                int spaces = maxWidth - letters, each = spaces / gaps, extra = spaces % gaps;
                for (int k = i; k < j; ++k) {
                    line += words[k];
                    if (k < j - 1) line += string(each + (k - i < extra ? 1 : 0), ' ');
                }
            }
            res.push_back(line);
            i = j;
        }
        return res;
    }
};

int main() {
    Solution s;
    {
        vector<string> w{"This", "is", "an", "example", "of", "text", "justification."};
        assert((s.fullJustify(w, 16) ==
                vector<string>{"This    is    an", "example  of text", "justification.  "}));
    }
    {
        vector<string> w{"What", "must", "be", "acknowledgment", "shall", "be"};
        assert((s.fullJustify(w, 16) ==
                vector<string>{"What   must   be", "acknowledgment  ", "shall be        "}));
    }
    {   // edge: a word exactly the width
        vector<string> w{"abc"};
        assert((s.fullJustify(w, 3) == vector<string>{"abc"}));
    }
    {   // uneven split: the left gap gets the extra space
        vector<string> w{"a", "b", "c", "dddd"};
        assert((s.fullJustify(w, 6) == vector<string>{"a  b c", "dddd  "}));
    }
    cout << "0068-text-justification: OK\n";
}
