#include <iostream>
#include <unordered_map>
#include <string>
#include <shared_mutex>
#include <memory>
#include <mutex>
#include <bits/stdc++.h>

using namespace std;

class TrieNode {
public:
    unordered_map<char, TrieNode*> children;
    bool isEndOfWord = false;
    shared_mutex nodeMutex; // fine-grained lock per node
};

class ConcurrentTrie {
private:
    TrieNode* root;

public:
    ConcurrentTrie() {
        root = new TrieNode();
    }

    // Insert a word
    void insert(const string& word) {
        auto node = root;
        for (char c : word) {
            unique_lock<shared_mutex> lock(node->nodeMutex);
            if (!node->children.count(c)) {
                node->children[c] = new TrieNode();
            }
            node = node->children[c];
        }
        unique_lock<shared_mutex> lock(node->nodeMutex);
        node->isEndOfWord = true;
    }

    // Search for a word
    bool search(const string& word) const {
        auto node = root;
        for (char c : word) {
            shared_lock<shared_mutex> lock(node->nodeMutex);
            if (!node->children.count(c)) return false;
            node = node->children.at(c);
        }
        shared_lock<shared_mutex> lock(node->nodeMutex);
        return node->isEndOfWord;
    }

    // Search for prefix
    bool startsWith(const string& prefix) const {
        auto node = root;
        for (char c : prefix) {
            shared_lock<shared_mutex> lock(node->nodeMutex);
            if (!node->children.count(c)) return false;
            node = node->children.at(c);
        }
        return true;
    }
};

// ---------------- Demo ----------------
int main() {
    ConcurrentTrie trie;

    // Insert words concurrently
    auto insertTask = [&](const vector<string>& words) {
        for (const auto& w : words) trie.insert(w);
    };

    vector<string> words1 = {"apple", "app", "apply"};
    vector<string> words2 = {"bat", "bath", "batman"};

    thread t1(insertTask, words1);
    thread t2(insertTask, words2);

    t1.join();
    t2.join();

    cout << "Search 'apple': " << trie.search("apple") << endl;   // 1
    cout << "Search 'bat': " << trie.search("bat") << endl;       // 1
    cout << "Search 'batman': " << trie.search("batman") << endl; // 1
    cout << "Search 'bats': " << trie.search("bats") << endl;     // 0
    cout << "Prefix 'app': " << trie.startsWith("app") << endl;   // 1
    cout << "Prefix 'ba': " << trie.startsWith("ba") << endl;     // 1

    return 0;
}