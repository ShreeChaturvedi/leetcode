// web-crawler | LC 1236 | Medium | PREMIUM | https://leetcode.com/problems/web-crawler/
// Approaches: 1) BFS from startUrl, visited set, hostname filter. O(V + E) <- primary
//             2) the same crawl as a DFS, for the shape contrast
//
// LeetCode supplies HtmlParser and the editor only ever sees `class Solution`. To make this file
// compile and run standalone, a minimal HtmlParser with the same public interface is defined below
// under `#ifndef LEETCODE_SUBMIT`, built from the (urls, edges, startUrl) triple the problem uses
// for custom testing. It also counts getUrls calls, so the tests can assert the crawler never
// fetches a page twice. Paste only `class Solution` (and the hostOf helper it carries).
//
// Note the signature: `crawl(string startUrl, HtmlParser htmlParser)` takes the parser BY VALUE.
// The stub therefore keeps its graph and its call counter behind shared_ptr, so a copy still talks
// about the same site.
//
// The problem is plain graph traversal; the content is the filter and the identity rule.
//
// Hostname. The statement guarantees every url is http, no https and no port, so the hostname is
// everything between "http://" and the next '/', and the url may have no '/' at all
// ("http://example.org"). Extract it and compare for EQUALITY. Comparing with a prefix test
// (url.rfind("http://" + host, 0) == 0) passes both official examples, because there the only
// foreign host is news.google.com, which shares no prefix with news.yahoo.com. It then happily
// crawls "http://news.yahoo.com.evil.com", which is a different site and a legal hostname under the
// stated character rules. SolutionPrefixWRONG below pins that down.
//
// Identity. "Consider the same URL with the trailing slash as a different URL": the visited set is
// keyed on the exact url string, with no normalizing, no stripping, no lowercasing. So
// "http://news.yahoo.com" and "http://news.yahoo.com/" are two pages that both get crawled, and
// they do share a hostname.
//
// startUrl is always in the answer, even when it links nowhere (official example 2 is exactly
// that), so seed the visited set and the result with it before the loop.
//
// "Do not crawl the same link twice" is about getUrls calls, not just about the output list. Mark a
// url visited when it is DISCOVERED, not when it is dequeued: a page reachable by two different
// paths would otherwise be fetched twice and reported twice. Neither official example has such a
// page (example 1's graph is a tree from the start node), so the diamond test below covers it.
//
// Bounds: at most 1000 urls of at most 300 characters, so a hash set of strings is fine and there
// is nothing to optimize. LC 1242 is this problem again with a thread pool; the sequential answer
// here is the thing that gets parallelized there.
#include <bits/stdc++.h>
using namespace std;

#ifndef LEETCODE_SUBMIT
// ===== Local stand-in for LeetCode's HtmlParser. Not part of the submission.
class HtmlParser {
public:
    HtmlParser()
        : adj_(make_shared<unordered_map<string, vector<string>>>()), calls_(make_shared<int>(0)) {}
    HtmlParser(const vector<string>& urls, const vector<vector<int>>& edges) : HtmlParser() {
        for (const string& u : urls) (*adj_)[u];
        for (const auto& e : edges) (*adj_)[urls[e[0]]].push_back(urls[e[1]]);
    }
    // The real interface: given a page, return the urls it links to.
    vector<string> getUrls(string url) {
        ++*calls_;
        auto it = adj_->find(url);
        return it == adj_->end() ? vector<string>{} : it->second;
    }
    int calls() const { return *calls_; }   // test-only, not on LeetCode's interface

private:
    shared_ptr<unordered_map<string, vector<string>>> adj_;
    shared_ptr<int> calls_;
};
#endif

// ===== Approach 1: BFS, visited set keyed on the exact url. Time O(V + E), Space O(V). PRIMARY.
// The result vector doubles as the queue: index i walks forward while new urls are appended behind
// it, so there is no separate queue and the output is in discovery order.
class Solution {
public:
    vector<string> crawl(string startUrl, HtmlParser htmlParser) {
        const string host = hostOf(startUrl);
        unordered_set<string> seen{startUrl};
        vector<string> order{startUrl};                       // startUrl is always part of the answer
        for (size_t i = 0; i < order.size(); ++i) {
            for (const string& next : htmlParser.getUrls(order[i])) {
                if (hostOf(next) != host) continue;           // equality, not a prefix test
                if (seen.insert(next).second)                 // mark on discovery, not on dequeue
                    order.push_back(next);
            }
        }
        return order;
    }

private:
    // All urls are "http://" + hostname + optional "/path". No https, no port.
    static string hostOf(const string& url) {
        const size_t start = 7;                               // strlen("http://")
        if (url.size() <= start) return url;
        size_t slash = url.find('/', start);
        return slash == string::npos ? url.substr(start) : url.substr(start, slash - start);
    }
};

// ===== Approach 2: the same crawl as a DFS. Time O(V + E), Space O(V).
// Identical output set, different order. Recursion depth is bounded by the number of urls (1000),
// so a chain of pages is safe here; the iterative version is what survives an unbounded site.
class SolutionDFS {
public:
    vector<string> crawl(string startUrl, HtmlParser htmlParser) {
        host_ = hostOf(startUrl);
        seen_.clear();
        out_.clear();
        seen_.insert(startUrl);
        out_.push_back(startUrl);
        dfs(startUrl, htmlParser);
        return out_;
    }

private:
    string host_;
    unordered_set<string> seen_;
    vector<string> out_;

    void dfs(const string& url, HtmlParser& parser) {
        for (const string& next : parser.getUrls(url)) {
            if (hostOf(next) != host_) continue;
            if (!seen_.insert(next).second) continue;
            out_.push_back(next);
            dfs(next, parser);
        }
    }

    static string hostOf(const string& url) {
        const size_t start = 7;
        if (url.size() <= start) return url;
        size_t slash = url.find('/', start);
        return slash == string::npos ? url.substr(start) : url.substr(start, slash - start);
    }
};

#ifndef LEETCODE_SUBMIT
// ===== The plausible wrong answer: filter by "does the url start with http://<host>". Correct on
// both official examples, and it crawls straight into news.yahoo.com.evil.com.
class SolutionPrefixWRONG {
public:
    vector<string> crawl(string startUrl, HtmlParser htmlParser) {
        size_t slash = startUrl.find('/', 7);
        string prefix = slash == string::npos ? startUrl : startUrl.substr(0, slash);
        unordered_set<string> seen{startUrl};
        vector<string> order{startUrl};
        for (size_t i = 0; i < order.size(); ++i)
            for (const string& next : htmlParser.getUrls(order[i]))
                if (next.rfind(prefix, 0) == 0 && seen.insert(next).second) order.push_back(next);
        return order;
    }
};

static vector<string> sorted(vector<string> v) {
    sort(v.begin(), v.end());
    return v;
}

// Runs both real approaches on one site and checks the url set plus the number of pages fetched.
static void check(const vector<string>& urls, const vector<vector<int>>& edges,
                  const string& startUrl, vector<string> want) {
    HtmlParser bfs(urls, edges);
    auto got = Solution().crawl(startUrl, bfs);
    assert(sorted(got) == sorted(want));
    assert(got.size() == want.size());                 // no duplicates in the output
    assert(bfs.calls() == (int)want.size());           // every crawled page fetched exactly once

    HtmlParser dfs(urls, edges);
    auto got2 = SolutionDFS().crawl(startUrl, dfs);
    assert(sorted(got2) == sorted(want));
    assert(dfs.calls() == (int)want.size());
}

int main() {
    {   // sample 1: start inside news.yahoo.com, news.google.com is filtered out
        vector<string> urls{"http://news.yahoo.com",
                            "http://news.yahoo.com/news",
                            "http://news.yahoo.com/news/topics/",
                            "http://news.google.com",
                            "http://news.yahoo.com/us"};
        vector<vector<int>> edges{{2, 0}, {2, 1}, {3, 2}, {3, 1}, {0, 4}};
        check(urls, edges, "http://news.yahoo.com/news/topics/",
              {"http://news.yahoo.com", "http://news.yahoo.com/news",
               "http://news.yahoo.com/news/topics/", "http://news.yahoo.com/us"});
    }
    {   // sample 2: start on news.google.com, every outgoing link is foreign
        vector<string> urls{"http://news.yahoo.com", "http://news.yahoo.com/news",
                            "http://news.yahoo.com/news/topics/", "http://news.google.com"};
        vector<vector<int>> edges{{0, 2}, {2, 1}, {3, 2}, {3, 1}, {3, 0}};
        check(urls, edges, "http://news.google.com", {"http://news.google.com"});
    }
    {   // a single page with no links at all
        check({"http://a.com"}, {}, "http://a.com", {"http://a.com"});
    }
    {   // self loop: crawled once, fetched once
        check({"http://a.com"}, {{0, 0}}, "http://a.com", {"http://a.com"});
    }
    {   // two-node cycle
        vector<string> urls{"http://a.com", "http://a.com/x"};
        check(urls, {{0, 1}, {1, 0}}, "http://a.com", {"http://a.com", "http://a.com/x"});
    }
    {   // diamond: D is reachable two ways. Marking visited on dequeue instead of on discovery
        // would fetch and report it twice, and neither official example has this shape.
        vector<string> urls{"http://a.com/A", "http://a.com/B", "http://a.com/C", "http://a.com/D"};
        vector<vector<int>> edges{{0, 1}, {0, 2}, {1, 3}, {2, 3}};
        check(urls, edges, "http://a.com/A",
              {"http://a.com/A", "http://a.com/B", "http://a.com/C", "http://a.com/D"});
    }
    {   // the trailing slash is a different url, same hostname: both pages get crawled
        vector<string> urls{"http://news.yahoo.com", "http://news.yahoo.com/"};
        check(urls, {{0, 1}}, "http://news.yahoo.com",
              {"http://news.yahoo.com", "http://news.yahoo.com/"});
    }
    {   // start on a bare hostname with no path, so hostOf must survive a url with no '/' after
        // "http://" on both sides of the comparison
        vector<string> urls{"http://a.com", "http://b.com"};
        check(urls, {{0, 1}, {1, 0}}, "http://a.com", {"http://a.com"});
    }
    {   // hostname lookalikes: a longer host that starts with the real one, and a shorter one the
        // real host starts with. Neither is the same site.
        vector<string> urls{"http://news.yahoo.com",
                            "http://news.yahoo.com.evil.com",
                            "http://news.yahoo.co",
                            "http://news.yahoo.com/us"};
        vector<vector<int>> edges{{0, 1}, {0, 2}, {0, 3}, {1, 3}};
        check(urls, edges, "http://news.yahoo.com",
              {"http://news.yahoo.com", "http://news.yahoo.com/us"});
    }

    {   // the prefix filter survives both official examples, then walks onto another site
        vector<string> s1{"http://news.yahoo.com", "http://news.yahoo.com/news",
                          "http://news.yahoo.com/news/topics/", "http://news.google.com",
                          "http://news.yahoo.com/us"};
        HtmlParser p1(s1, {{2, 0}, {2, 1}, {3, 2}, {3, 1}, {0, 4}});
        assert(sorted(SolutionPrefixWRONG().crawl("http://news.yahoo.com/news/topics/", p1)) ==
               sorted({"http://news.yahoo.com", "http://news.yahoo.com/news",
                       "http://news.yahoo.com/news/topics/", "http://news.yahoo.com/us"}));
        vector<string> s2{"http://news.yahoo.com", "http://news.yahoo.com/news",
                          "http://news.yahoo.com/news/topics/", "http://news.google.com"};
        HtmlParser p2(s2, {{0, 2}, {2, 1}, {3, 2}, {3, 1}, {3, 0}});
        assert(sorted(SolutionPrefixWRONG().crawl("http://news.google.com", p2)) ==
               sorted({"http://news.google.com"}));
        // the separator
        vector<string> sep{"http://news.yahoo.com", "http://news.yahoo.com.evil.com"};
        HtmlParser p3(sep, {{0, 1}});
        assert(sorted(SolutionPrefixWRONG().crawl("http://news.yahoo.com", p3)) ==
               sorted({"http://news.yahoo.com", "http://news.yahoo.com.evil.com"}));
        HtmlParser p4(sep, {{0, 1}});
        assert(sorted(Solution().crawl("http://news.yahoo.com", p4)) ==
               sorted({"http://news.yahoo.com"}));
    }

    {   // n at the stated limit: 1000 same-host pages plus 200 foreign ones, densely linked, and a
        // url at the 300-character limit.
        vector<string> urls;
        for (int i = 0; i < 1000; ++i) urls.push_back("http://a.com/p" + to_string(i));
        for (int i = 0; i < 200; ++i) urls.push_back("http://b" + to_string(i) + ".com/p");
        string longPath(300 - 18, 'z');                 // "http://a.com/long/" is 18 chars
        urls.push_back("http://a.com/long/" + longPath);
        assert(urls.back().size() == 300);              // the stated maximum url length

        vector<vector<int>> edges;
        mt19937 rng(1236);
        for (int i = 0; i < 1000; ++i) {
            edges.push_back({i, (i + 1) % 1000});               // one big cycle: everything reachable
            for (int k = 0; k < 5; ++k) edges.push_back({i, (int)(rng() % urls.size())});
        }
        edges.push_back({0, (int)urls.size() - 1});             // the 300-char page

        vector<string> want(urls.begin(), urls.begin() + 1000);
        want.push_back(urls.back());
        check(urls, edges, "http://a.com/p0", want);
    }

    puts("web-crawler: ok");
}
#endif
