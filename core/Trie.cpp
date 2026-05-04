#include "Trie.h"
#include <queue>

Trie::Trie() {
    root = new TrieNode();
}

Trie::~Trie() {
    delete root;
}

void Trie::insert(const std::string& word) {
    TrieNode* cur = root;
    for (char c : word) {
        char lc = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        if (!cur->children.count(lc)) {
            cur->children[lc] = new TrieNode();
            ++nodeCount;
        }
        cur = cur->children[lc];
    }
    if (!cur->isEnd) {
        cur->isEnd  = true;
        cur->fullWord = word;
        ++wordCount;
    }
}

void Trie::collectWords(TrieNode* node, std::vector<std::string>& results, int limit) const {
    if ((int)results.size() >= limit) return;
    if (node->isEnd) results.push_back(node->fullWord);
    for (auto& [ch, child] : node->children)
        collectWords(child, results, limit);
}

std::vector<std::string> Trie::prefixSearch(const std::string& prefix, int limit) const {
    TrieNode* cur = root;
    for (char c : prefix) {
        char lc = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        if (!cur->children.count(lc)) return {};
        cur = cur->children[lc];
    }
    std::vector<std::string> results;
    collectWords(cur, results, limit);
    return results;
}

bool Trie::contains(const std::string& word) const {
    TrieNode* cur = root;
    for (char c : word) {
        char lc = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        if (!cur->children.count(lc)) return false;
        cur = cur->children[lc];
    }
    return cur->isEnd;
}
