/*
 * Problem : Group Anagrams (LeetCode 49)
 * Link    : https://leetcode.com/problems/group-anagrams/
 * Pattern : Arrays & Hashing
 * Level   : Medium
 *
 * Task    : Partition a list of lowercase words into groups whose members use exactly the same letters.
 * Idea    : Comparing every pair is O(n^2 * k). Instead give each word a canonical key that is the
 *           same for all rearrangements and different otherwise, then bucket words by key in a hash map.
 *           Two words are anagrams exactly when their letter counts match, so the 26 counts are such a
 *           key (O(k)); the sorted word also works (O(k log k)). The count key is used here.
 * Time    : O(n * k)  Space : O(n * k)       (n words, k = max length)
 * Pitfalls: Empty strings are anagrams of each other; output order is unspecified, so normalize
 *           before comparing; the count key needs a separator or fixed width to stay unambiguous.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, vector<string>> groups;
        for (const string& w : strs) {
            string key(26, 0);  // one char per letter count (counts fit since length <= 100)
            for (char c : w) key[c - 'a']++;
            groups[key].push_back(w);
        }
        vector<vector<string>> result;
        result.reserve(groups.size());
        for (auto& [key, words] : groups) result.push_back(move(words));
        return result;
    }
};

// Sort inside each group, then sort the groups, so any valid output compares equal.
vector<vector<string>> normalize(vector<vector<string>> g) {
    for (auto& grp : g) sort(grp.begin(), grp.end());
    sort(g.begin(), g.end());
    return g;
}

int main() {
    Solution s;
    {
        vector<string> a{"eat", "tea", "tan", "ate", "nat", "bat"};
        vector<vector<string>> want{{"ate", "eat", "tea"}, {"bat"}, {"nat", "tan"}};
        assert((normalize(s.groupAnagrams(a)) == normalize(want)));
    }
    {
        vector<string> a{""};
        vector<vector<string>> want{{""}};
        assert((normalize(s.groupAnagrams(a)) == want));
    }
    {
        vector<string> a{"a"};
        vector<vector<string>> want{{"a"}};
        assert((normalize(s.groupAnagrams(a)) == want));
    }
    {
        vector<string> a{"ab", "ba", "abb", "bab", ""};  // same letters, different counts stay apart
        vector<vector<string>> want{{""}, {"ab", "ba"}, {"abb", "bab"}};
        assert((normalize(s.groupAnagrams(a)) == normalize(want)));
    }
    cout << "0049-group-anagrams: OK\n";
}
