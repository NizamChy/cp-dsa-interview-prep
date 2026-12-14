/*
 * Problem : Design Twitter (LeetCode 355)
 * Link    : https://leetcode.com/problems/design-twitter/
 * Pattern : Heaps (k-way merge of sorted lists)
 * Level   : Medium
 *
 * Task    : Build a tiny social feed: users post tweets, follow/unfollow others, and fetch the 10
 *           newest tweet ids from themselves and everyone they follow.
 * Idea    : Each user's tweets are appended with a global increasing timestamp, so every user's
 *           list is already sorted by time. The feed is then "merge F sorted lists, take the first
 *           10", which is the k-way merge from LC 23: put each list's newest tweet in a max-heap,
 *           pop the newest overall, and push the next-older tweet from the same user. Correct
 *           because the newest remaining tweet overall must be the newest remaining tweet of SOME
 *           user, and the heap holds exactly those candidates.
 * Time    : post/follow/unfollow O(1); getNewsFeed O(F + 10 log F), F = followees
 * Space   : O(total tweets + follow edges)
 * Pitfalls: A user always sees their own tweets; following yourself must not duplicate them;
 *           unfollowing someone you do not follow is a no-op.
 */
#include <bits/stdc++.h>
using namespace std;

class Twitter {
    int clock_ = 0;
    unordered_map<int, vector<pair<int, int>>> tweets;  // user -> (time, tweetId), time ascending
    unordered_map<int, unordered_set<int>> following;

public:
    Twitter() {}

    void postTweet(int userId, int tweetId) { tweets[userId].push_back({clock_++, tweetId}); }

    vector<int> getNewsFeed(int userId) {
        // (time, tweetId, user, index into that user's list); newest on top
        priority_queue<tuple<int, int, int, int>> pq;
        auto addNewest = [&](int u) {
            auto it = tweets.find(u);
            if (it == tweets.end() || it->second.empty()) return;
            int i = (int)it->second.size() - 1;
            pq.push({it->second[i].first, it->second[i].second, u, i});
        };
        addNewest(userId);
        auto f = following.find(userId);
        if (f != following.end())
            for (int u : f->second)
                if (u != userId) addNewest(u);

        vector<int> feed;
        while (!pq.empty() && feed.size() < 10) {
            auto [t, id, u, i] = pq.top();
            pq.pop();
            (void)t;
            feed.push_back(id);
            if (i > 0) {
                const auto& lst = tweets[u];
                pq.push({lst[i - 1].first, lst[i - 1].second, u, i - 1});
            }
        }
        return feed;
    }

    void follow(int followerId, int followeeId) {
        if (followerId != followeeId) following[followerId].insert(followeeId);
    }

    void unfollow(int followerId, int followeeId) {
        auto it = following.find(followerId);
        if (it != following.end()) it->second.erase(followeeId);
    }
};

int main() {
    {
        Twitter tw;
        tw.postTweet(1, 5);
        assert((tw.getNewsFeed(1) == vector<int>{5}));
        tw.follow(1, 2);
        tw.postTweet(2, 6);
        assert((tw.getNewsFeed(1) == vector<int>{6, 5}));
        tw.unfollow(1, 2);
        assert((tw.getNewsFeed(1) == vector<int>{5}));
    }
    {
        Twitter tw;  // edge: unknown user, self-follow, unfollow of a stranger
        assert((tw.getNewsFeed(42).empty()));
        tw.postTweet(1, 100);
        tw.follow(1, 1);
        tw.unfollow(1, 7);
        assert((tw.getNewsFeed(1) == vector<int>{100}));
    }
    {
        Twitter tw;  // only the 10 newest, interleaved across users
        for (int i = 0; i < 12; ++i) tw.postTweet(i % 2 == 0 ? 3 : 4, i);
        tw.follow(3, 4);
        assert((tw.getNewsFeed(3) == vector<int>{11, 10, 9, 8, 7, 6, 5, 4, 3, 2}));
        assert((tw.getNewsFeed(4) == vector<int>{11, 9, 7, 5, 3, 1}));
    }
    cout << "0355-design-twitter: OK\n";
}
