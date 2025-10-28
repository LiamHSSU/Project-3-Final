#pragma once
#include <string>

struct TreeNode {
    std::string word;
    std::string key_word;
    int freq = 0;
    TreeNode* left = nullptr;
    TreeNode* right = nullptr;

    TreeNode() = default;
    TreeNode(std::string w, int f, std::string key)
            : word(std::move(w)), key_word(std::move(key)), freq(f) {}
    TreeNode(std::string w) : word(std::move(w)), key_word(word), freq(1) {}

};

