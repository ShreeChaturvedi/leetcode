// design-twitter | LC 355 | Medium | https://leetcode.com/problems/design-twitter/
// Approaches: 1) per-user tweet log + follow set, feed by k-way merge of the tails  <- primary
//             2) same store, feed by gathering everything and sorting, the O(total log total) baseline
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: append-only logs, k-way merge for the feed. PRIMARY.
// post O(1), follow/unfollow O(1), getNewsFeed O(f log f) where f is the number of sources followed.
//
// The store is two maps: tweets[user] is a vector of (time, id) and following[user] is a set of ids. A
// single global counter stamps every tweet, which is what makes "most recent" a total order across
// users; comparing tweet ids instead would be wrong, since the statement only promises they are unique.
//
// The feed is the top 10 of a merge, not a sort. Because each user's log is append-only it is already
// ascending in time, so the newest tweet of each source is its last element and the answer is the first
// 10 elements of a k-way merge of the reversed logs. A max-heap holds one cursor per source, and each
// pop pushes back that source's next-older tweet. Only 10 pops happen no matter how many tweets exist,
// so a user with 30000 tweets costs the same as one with 10. Approach 2 touches every tweet ever posted
// by every source and is the thing this avoids.
//
// The two cases that break implementations, both about the user's relationship to themself:
//
//   - The user's own tweets are in their feed by definition ("posted by users who the user followed or
//     by the user themself"), so they are added as a source unconditionally and are never represented
//     as an edge in `following`. follow(u, u) is rejected on the way in and any self edge is skipped
//     during the merge, so a self-follow cannot duplicate a user's own tweets into their feed twice.
//   - unfollow(u, u) must be a no-op. It is, precisely because the self edge was never stored. The
//     version that models "you follow yourself" as a real edge passes every official sample and then
//     empties a user's own feed the first time they unfollow themself: see TwitterSelfFollowWRONG.
//
// following[user] is a set rather than a vector, so following the same person twice does not merge
// their log in twice and unfollow does not have to remove duplicates.
class Twitter {
    int clock = 0;
    unordered_map<int, vector<pair<int, int>>> tweets;   // user -> (time, tweetId), ascending by time
    unordered_map<int, unordered_set<int>> following;    // never contains a self edge

public:
    Twitter() {}

    void postTweet(int userId, int tweetId) {
        tweets[userId].push_back({clock++, tweetId});
    }

    vector<int> getNewsFeed(int userId) {
        vector<const vector<pair<int, int>>*> src;
        auto addSource = [&](int u) {
            auto it = tweets.find(u);
            if (it != tweets.end() && !it->second.empty()) src.push_back(&it->second);
        };
        addSource(userId);                               // always, follow set or not
        auto f = following.find(userId);
        if (f != following.end())
            for (int v : f->second)
                if (v != userId) addSource(v);           // guard again: never merge one log twice

        priority_queue<tuple<int, int, int>> pq;         // (time, source index, position in that log)
        for (int i = 0; i < (int)src.size(); ++i)
            pq.push({src[i]->back().first, i, (int)src[i]->size() - 1});

        vector<int> feed;
        while ((int)feed.size() < 10 && !pq.empty()) {
            auto [t, i, pos] = pq.top();
            pq.pop();
            feed.push_back((*src[i])[pos].second);
            if (pos > 0) pq.push({(*src[i])[pos - 1].first, i, pos - 1});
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

// ===== Approach 2: gather every candidate tweet, sort, take 10.
// Same data, no heap. Correct and much easier to get right, and it is the baseline the merge is checked
// against below. It is also why the merge exists: the work here is proportional to the total number of
// tweets the user can see, so a heavy poster makes every one of their followers' feeds slow, and with
// 3e4 calls that is the difference that matters.
class TwitterSorting {
    int clock = 0;
    unordered_map<int, vector<pair<int, int>>> tweets;
    unordered_map<int, unordered_set<int>> following;
public:
    void postTweet(int userId, int tweetId) { tweets[userId].push_back({clock++, tweetId}); }
    vector<int> getNewsFeed(int userId) {
        vector<pair<int, int>> all;
        auto take = [&](int u) {
            auto it = tweets.find(u);
            if (it != tweets.end()) all.insert(all.end(), it->second.begin(), it->second.end());
        };
        take(userId);
        auto f = following.find(userId);
        if (f != following.end())
            for (int v : f->second) if (v != userId) take(v);
        sort(all.rbegin(), all.rend());                  // newest first
        vector<int> feed;
        for (int i = 0; i < (int)all.size() && i < 10; ++i) feed.push_back(all[i].second);
        return feed;
    }
    void follow(int a, int b) { if (a != b) following[a].insert(b); }
    void unfollow(int a, int b) { auto it = following.find(a); if (it != following.end()) it->second.erase(b); }
};

// ===== WRONG: models "a user follows themself" as a real edge in the follow set.
// It is a tempting simplification, because getNewsFeed then has exactly one source list to iterate and
// no special case for the user's own tweets. It passes the entire official sample, which never calls
// unfollow(u, u). Then the first self-unfollow deletes the edge that was carrying the user's own
// tweets, and their feed goes empty while their tweets are still posted. Separated below with
// postTweet(1,5), unfollow(1,1), getNewsFeed(1), which must still be [5].
class TwitterSelfFollowWRONG {
    int clock = 0;
    unordered_map<int, vector<pair<int, int>>> tweets;
    unordered_map<int, unordered_set<int>> following;
public:
    void postTweet(int userId, int tweetId) {
        following[userId].insert(userId);                // the bug: self as an ordinary edge
        tweets[userId].push_back({clock++, tweetId});
    }
    vector<int> getNewsFeed(int userId) {
        vector<pair<int, int>> all;
        auto f = following.find(userId);
        if (f != following.end())
            for (int v : f->second) {
                auto it = tweets.find(v);
                if (it != tweets.end()) all.insert(all.end(), it->second.begin(), it->second.end());
            }
        sort(all.rbegin(), all.rend());
        vector<int> feed;
        for (int i = 0; i < (int)all.size() && i < 10; ++i) feed.push_back(all[i].second);
        return feed;
    }
    void follow(int a, int b) { following[a].insert(b); }
    void unfollow(int a, int b) { auto it = following.find(a); if (it != following.end()) it->second.erase(b); }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // the statement's sequence, every return value asserted
        Twitter t;
        t.postTweet(1, 5);
        assert((t.getNewsFeed(1) == vector<int>{5}));
        t.follow(1, 2);
        t.postTweet(2, 6);
        assert((t.getNewsFeed(1) == vector<int>{6, 5}));
        t.unfollow(1, 2);
        assert((t.getNewsFeed(1) == vector<int>{5}));
    }
    {   // the self-follow model passes that entire sequence too
        TwitterSelfFollowWRONG t;
        t.postTweet(1, 5);
        assert((t.getNewsFeed(1) == vector<int>{5}));
        t.follow(1, 2);
        t.postTweet(2, 6);
        assert((t.getNewsFeed(1) == vector<int>{6, 5}));
        t.unfollow(1, 2);
        assert((t.getNewsFeed(1) == vector<int>{5}));
    }
    {   // the separating case: unfollowing yourself must not remove you from your own feed
        Twitter t;
        t.postTweet(1, 5);
        t.unfollow(1, 1);
        assert((t.getNewsFeed(1) == vector<int>{5}));
        TwitterSelfFollowWRONG w;
        w.postTweet(1, 5);
        w.unfollow(1, 1);
        assert(w.getNewsFeed(1).empty());                // lost its own tweet
    }
    {   // following yourself must not double the feed, and following someone twice must not either
        Twitter t;
        t.postTweet(1, 5);
        t.follow(1, 1);
        assert((t.getNewsFeed(1) == vector<int>{5}));
        t.postTweet(2, 6);
        t.follow(1, 2);
        t.follow(1, 2);
        assert((t.getNewsFeed(1) == vector<int>{6, 5}));
        t.unfollow(1, 3);                                // never followed: no-op, no crash
        assert((t.getNewsFeed(1) == vector<int>{6, 5}));
    }
    {   // a user with no tweets and no follows, and a follower whose followee has never posted
        Twitter t;
        assert(t.getNewsFeed(9).empty());
        t.follow(9, 8);
        assert(t.getNewsFeed(9).empty());
        t.postTweet(8, 1);
        assert((t.getNewsFeed(9) == vector<int>{1}));
    }
    {   // the cap: 15 tweets, newest 10 only, most recent first
        Twitter t;
        for (int i = 0; i < 15; ++i) t.postTweet(1, 100 + i);
        vector<int> want;
        for (int i = 14; i >= 5; --i) want.push_back(100 + i);
        assert(t.getNewsFeed(1) == want);
    }
    {   // following is not time-scoped: a new follow exposes tweets posted before it
        Twitter t;
        t.postTweet(2, 20);
        t.postTweet(3, 30);
        t.postTweet(1, 10);
        t.follow(1, 2);
        t.follow(1, 3);
        assert((t.getNewsFeed(1) == vector<int>{10, 30, 20}));   // global clock order, not per user
    }
    {   // the merge against the sorting baseline, on a random op stream over a small user set
        mt19937 rng(355);
        Twitter fast;
        TwitterSorting slow;
        int nextTweet = 0;
        for (int op = 0; op < 4000; ++op) {
            int u = 1 + (int)(rng() % 6), v = 1 + (int)(rng() % 6);
            switch (rng() % 4) {
                case 0: fast.postTweet(u, nextTweet); slow.postTweet(u, nextTweet); ++nextTweet; break;
                case 1: fast.follow(u, v); slow.follow(u, v); break;
                case 2: fast.unfollow(u, v); slow.unfollow(u, v); break;
                default: assert(fast.getNewsFeed(u) == slow.getNewsFeed(u)); break;
            }
        }
    }
    {   // the call bound with everything on one heavy poster: 3e4 tweets, then feeds that must not walk
        // the whole log
        Twitter t;
        for (int i = 0; i < 30000; ++i) t.postTweet(1, i);
        t.follow(2, 1);
        for (int i = 0; i < 1000; ++i) {
            vector<int> feed = t.getNewsFeed(2);
            assert(feed.size() == 10 && feed[0] == 29999 && feed[9] == 29990);
        }
    }
    puts("design-twitter: ok");
}
#endif
