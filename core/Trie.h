#ifndef TRIE_H
#define TRIE_H

#include <string>
#include <vector>
#include <unordered_map>


struct TrieNode {
    std::unordered_map<char, TrieNode*> children;
    bool        isEnd = false;
    std::string fullWord;

    ~TrieNode() {
        for (auto& [ch, child] : children) delete child;
    }
};


class Trie {
    TrieNode* root;
    int       wordCount = 0;
    int       nodeCount = 0;

    void collectWords(TrieNode* node, std::vector<std::string>& results, int limit) const;

public:
    Trie();
    ~Trie();

    void insert(const std::string& word);

    std::vector<std::string> prefixSearch(const std::string& prefix, int limit = 10) const;
    bool contains(const std::string& word) const;

    int getWordCount() const { return wordCount; }
    int getNodeCount() const { return nodeCount; }
};

#endif
