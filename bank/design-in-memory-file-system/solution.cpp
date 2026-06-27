// design-in-memory-file-system | LC 588 | Hard | PREMIUM | https://leetcode.com/problems/design-in-memory-file-system/
// Approaches: 1) trie of directories, children in an ordered std::map  <- primary
//             2) same trie with unordered_map children and an explicit sort inside ls
//
// A file system is a trie keyed on path components. One node type serves both cases: a directory
// owns children, a file owns content, and nothing else differs. mkdir and addContentToFile both
// walk the components creating what is missing, ls walks and then either reports the one file name
// or the children.
//
// The two details the statement actually pins down:
//   - ls on a FILE path returns a one-element list holding that file's name, not its content and
//     not an empty list. Only ls on a directory lists children.
//   - the listing is lexicographic. An ordered map gives that for free at O(log n) per child
//     lookup; a hash map makes lookups O(1) and pays for the sort inside ls instead. With at most
//     300 calls either is irrelevant, so the choice is about which operation you expect to
//     dominate: real file systems get far more path lookups than listings.
// "/" is the only path that ends in '/', so splitting on '/' has to yield zero components for it
// rather than one empty component.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: trie with ordered children. ls O(depth*log w + k), mkdir/add O(depth*log w).
// PRIMARY.
class FileSystem {
public:
    FileSystem() : root(new Node()) {}

    vector<string> ls(string path) {
        vector<string> parts = split(path);
        Node* node = root.get();
        for (const string& part : parts) node = node->children[part].get();
        if (node->isFile) return {parts.back()};       // a file lists as just its own name
        vector<string> names;
        for (const auto& [name, child] : node->children) names.push_back(name);
        return names;                                  // std::map already has them sorted
    }

    void mkdir(string path) {
        walkCreating(split(path));
    }

    void addContentToFile(string filePath, string content) {
        Node* node = walkCreating(split(filePath));
        node->isFile = true;
        node->content += content;                      // create or append, same line
    }

    string readContentFromFile(string filePath) {
        return walkCreating(split(filePath))->content;
    }

private:
    struct Node {
        map<string, unique_ptr<Node>> children;
        string content;
        bool isFile = false;
    };

    unique_ptr<Node> root;

    static vector<string> split(const string& path) {
        vector<string> parts;
        string cur;
        for (char c : path) {
            if (c == '/') {
                if (!cur.empty()) parts.push_back(cur);
                cur.clear();
            } else {
                cur += c;
            }
        }
        if (!cur.empty()) parts.push_back(cur);
        return parts;                                  // "/" -> {}
    }

    Node* walkCreating(const vector<string>& parts) {
        Node* node = root.get();
        for (const string& part : parts) {
            auto& slot = node->children[part];
            if (!slot) slot = make_unique<Node>();
            node = slot.get();
        }
        return node;
    }
};

// ===== Approach 2: same trie, hash-map children, sort inside ls.
// O(depth) per lookup, O(k log k) per ls. Better when lookups dominate listings.
class FileSystemHashed {
public:
    FileSystemHashed() : root(new Node()) {}

    vector<string> ls(string path) {
        vector<string> parts = split(path);
        Node* node = root.get();
        for (const string& part : parts) node = node->children[part].get();
        if (node->isFile) return {parts.back()};
        vector<string> names;
        for (const auto& [name, child] : node->children) names.push_back(name);
        sort(names.begin(), names.end());
        return names;
    }

    void mkdir(string path) { walkCreating(split(path)); }

    void addContentToFile(string filePath, string content) {
        Node* node = walkCreating(split(filePath));
        node->isFile = true;
        node->content += content;
    }

    string readContentFromFile(string filePath) { return walkCreating(split(filePath))->content; }

private:
    struct Node {
        unordered_map<string, unique_ptr<Node>> children;
        string content;
        bool isFile = false;
    };

    unique_ptr<Node> root;

    static vector<string> split(const string& path) {
        vector<string> parts;
        string cur;
        for (char c : path) {
            if (c == '/') { if (!cur.empty()) parts.push_back(cur); cur.clear(); }
            else cur += c;
        }
        if (!cur.empty()) parts.push_back(cur);
        return parts;
    }

    Node* walkCreating(const vector<string>& parts) {
        Node* node = root.get();
        for (const string& part : parts) {
            auto& slot = node->children[part];
            if (!slot) slot = make_unique<Node>();
            node = slot.get();
        }
        return node;
    }
};

#ifndef LEETCODE_SUBMIT
template <class FS>
static void runAll(const char* which) {
    (void)which;
    // The operation sequence from Example 1, asserting every return value in order.
    {
        FS fs;
        assert(fs.ls("/") == vector<string>{});
        fs.mkdir("/a/b/c");
        fs.addContentToFile("/a/b/c/d", "hello");
        assert((fs.ls("/") == vector<string>{"a"}));
        assert(fs.readContentFromFile("/a/b/c/d") == "hello");
    }

    // ls on a file path returns the file's NAME, not its content, and not the parent's listing.
    {
        FS fs;
        fs.addContentToFile("/file", "x");
        assert((fs.ls("/file") == vector<string>{"file"}));
        assert(fs.readContentFromFile("/file") == "x");
    }

    // Lexicographic order, with the entries created out of order and mixing files and directories.
    {
        FS fs;
        fs.mkdir("/zeta");
        fs.addContentToFile("/beta", "b");
        fs.mkdir("/alpha");
        fs.addContentToFile("/gamma", "g");
        assert((fs.ls("/") == vector<string>{"alpha", "beta", "gamma", "zeta"}));
    }

    // mkdir creates every missing intermediate directory, and each level lists correctly.
    {
        FS fs;
        fs.mkdir("/a/b/c");
        assert((fs.ls("/") == vector<string>{"a"}));
        assert((fs.ls("/a") == vector<string>{"b"}));
        assert((fs.ls("/a/b") == vector<string>{"c"}));
        assert(fs.ls("/a/b/c") == vector<string>{});   // an empty directory lists as empty
    }

    // addContentToFile appends on an existing file and creates on a missing one.
    {
        FS fs;
        fs.mkdir("/dir");
        fs.addContentToFile("/dir/log", "aaa");
        fs.addContentToFile("/dir/log", "bbb");
        fs.addContentToFile("/dir/log", "ccc");
        assert(fs.readContentFromFile("/dir/log") == "aaabbbccc");
        assert((fs.ls("/dir") == vector<string>{"log"}));
        assert((fs.ls("/dir/log") == vector<string>{"log"}));
    }

    // Same name at different depths is a different entry; same name in one directory is one entry.
    {
        FS fs;
        fs.mkdir("/a/a/a");
        fs.addContentToFile("/a/a/a/a", "deep");
        assert((fs.ls("/a") == vector<string>{"a"}));
        assert((fs.ls("/a/a/a") == vector<string>{"a"}));
        assert(fs.readContentFromFile("/a/a/a/a") == "deep");
    }

    // Path length at the stated limit of 100 characters: 49 nested one-letter directories plus a
    // file, and 300 operations, the stated call ceiling.
    {
        FS fs;
        string path;
        for (int i = 0; i < 49; ++i) path += "/a";
        assert(path.size() == 98);
        fs.mkdir(path);
        string file = path + "/z";
        for (int i = 0; i < 250; ++i) fs.addContentToFile(file, "y");
        assert(fs.readContentFromFile(file) == string(250, 'y'));
        assert((fs.ls(path) == vector<string>{"z"}));
    }

    // A wide directory: 26 single-letter children inserted in reverse, listed in order.
    {
        FS fs;
        for (int c = 25; c >= 0; --c) fs.mkdir(string("/") + char('a' + c));
        vector<string> want;
        for (int c = 0; c < 26; ++c) want.push_back(string(1, char('a' + c)));
        assert(fs.ls("/") == want);
    }
}

int main() {
    runAll<FileSystem>("ordered");
    runAll<FileSystemHashed>("hashed");
    puts("design-in-memory-file-system: ok");
}
#endif
