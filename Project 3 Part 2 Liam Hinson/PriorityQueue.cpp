#include "PriorityQueue.h"
#include <algorithm>
#include <cassert>

//old function i used had sort since i couldn't figure this out in an older version of the code.
PriorityQueue::PriorityQueue(std::vector<TreeNode*> nodes) {
    for (TreeNode* node : nodes) {
        bool inserted = false;
        for (auto it = items_.begin(); it != items_.end(); ++it) {
            if (higherPriority(node, *it)) {
                items_.insert(it, node);
                inserted = true;
                break;
            }
        }
        if (!inserted) {
            items_.push_back(node);
        }
    }
}


std::size_t PriorityQueue::size() const noexcept {
    return items_.size();
}
bool PriorityQueue::empty() const noexcept {
    return items_.empty();
}

TreeNode* PriorityQueue::findMin() const noexcept {
    return items_.empty() ? nullptr : items_.back();
}

TreeNode* PriorityQueue::extractMin() noexcept {
    if (items_.empty()) return nullptr;
    TreeNode* m = items_.back();
    items_.pop_back();
    return m;
}

void PriorityQueue::insert(TreeNode* node) {
    auto it = items_.end();

    for (auto iter = items_.begin(); iter != items_.end(); ++iter) {
        if (higherPriority(node, *iter)) {
            it = iter;
            break;
        }
    }
    items_.insert(it, node);
}


void PriorityQueue::print(std::ostream& os) const {
    for (const auto* n : items_) {
        os << '(' << n->freq << ',' << n->key_word << ") ";
    }
    os << '\n';
}

bool PriorityQueue::isSorted() const {
    for (std::size_t i = 1; i < items_.size(); ++i) {
        if (!higherPriority(items_[i-1], items_[i])) return false;
    }
    return true;
}

void PriorityQueue::deleteMin() noexcept {
    if (!items_.empty()) {
        items_.pop_back();
    }
}

bool PriorityQueue::higherPriority(const TreeNode *a, const TreeNode *b) noexcept {
    if (a->freq != b->freq)
        return a->freq > b->freq;
    return a->key_word < b->key_word;
}


