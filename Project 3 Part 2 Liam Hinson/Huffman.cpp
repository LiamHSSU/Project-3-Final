#include "Huffman.h"

HuffmanTree HuffmanTree::buildFromCounts(const std::vector<std::pair<std::string,int>>& counts) {
    std::vector<TreeNode*> leaves;
    leaves.reserve(counts.size());
    for (const std::pair<std::string, int>& pair : counts) {
        const std::string& w = pair.first;
        const int& c = pair.second;

        TreeNode* node = new TreeNode(w, c, w);
        leaves.push_back(node);
    }

    HuffmanTree tree;
    if (leaves.empty()){
        tree.root_ = nullptr; return tree;
    }

    PriorityQueue queue(std::move(leaves));

    while (queue.size() > 1) {
        TreeNode* a = queue.extractMin();
        TreeNode* b = queue.extractMin();

        std::string min_key = (a->key_word < b->key_word) ? a->key_word : b->key_word;

        TreeNode* parent = new TreeNode("", a->freq + b->freq, min_key);
        parent->left = a;
        parent->right = b;
        queue.insert(parent);
    }

    tree.root_ = queue.extractMin();
    return tree;
}

HuffmanTree::~HuffmanTree(){
    destroy(root_);
}

void HuffmanTree::destroy(TreeNode* n) noexcept {
    if (!n) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
}

void HuffmanTree::assignCodes(std::vector<std::pair<std::string,std::string>>& out) const {
    out.clear();
    std::string prefix;
    assignCodesDFS(root_, prefix, out);
}

void HuffmanTree::assignCodesDFS(const TreeNode* n, std::string& prefix, std::vector<std::pair<std::string,std::string>>& out) {
    if (!n) return;
    if (!n->left && !n->right) {
        // if else statement
        std::string code = prefix.empty() ? "0" : prefix;
        out.emplace_back(n->word, code);
        return;
    }
    prefix.push_back('0');
    assignCodesDFS(n->left, prefix, out);
    prefix.pop_back();

    prefix.push_back('1');
    assignCodesDFS(n->right, prefix, out);
    prefix.pop_back();
}

error_type HuffmanTree::writeHeader(std::ostream& os) const {
    if (!os){
        return UNABLE_TO_OPEN_FILE_FOR_WRITING;
    }
    std::string prefix;
    writeHeaderPreorder(root_, os, prefix);
    // if else statement
    return os ? NO_ERROR : FAILED_TO_WRITE_FILE;
}

void HuffmanTree::writeHeaderPreorder(const TreeNode* n, std::ostream& os, std::string& prefix) {
    if (!n) return;
    if (!n->left && !n->right) {
        std::string code = prefix.empty() ? "0" : prefix;
        os << n->word << ' ' << code << '\n';
        return;
    }
    prefix.push_back('0');
    writeHeaderPreorder(n->left, os, prefix);
    prefix.pop_back();

    prefix.push_back('1');
    writeHeaderPreorder(n->right, os, prefix);
    prefix.pop_back();
}

error_type HuffmanTree::encode(const std::vector<std::string>& tokens, std::ostream& os_bits, int wrap_cols) const {
    if (!os_bits) {
        return UNABLE_TO_OPEN_FILE_FOR_WRITING;
    }

    std::vector<std::pair<std::string, std::string>> pairs;
    assignCodes(pairs);

    int col = 0;
    for (const std::string& token : tokens) {
        std::string code;
        bool found = false;
        for (const auto& pair : pairs) {
            if (pair.first == token) {
                code = pair.second;
                found = true;
                break;
            }
        }
        // continue with the code
        if (!found) {
            continue;
        }
        // really like this style of for looping
        for (char bit : code) {
            os_bits.put(bit);
            if (++col == wrap_cols) {
                os_bits.put('\n');
                col = 0;
            }
        }
    }

    if (col != 0) {
        os_bits.put('\n');
    }
    // if else statement
    return os_bits ? NO_ERROR : FAILED_TO_WRITE_FILE;
}