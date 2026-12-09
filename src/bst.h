#ifndef BST_H
#define BST_H

#include <string>
#include "dyn_array.h"
#include "levenshtein.h"
#include "phonetic.h"
#include "mem_track.h"

// Unbalanced binary search tree keyed by phonetic code.
// Each node keeps a bucket of names that share the key.
class BST {
    struct Node {
        std::string key;
        DynArray<std::string> bucket;
        Node* left;
        Node* right;
        Node(const std::string& k) : key(k), left(nullptr), right(nullptr) {}
    };

    Node* root_;
    size_t count_;

    // Frees all nodes iteratively (no recursion, safe for deep chains).
    // Trick: rotate the left child up until none remains, then delete.
    void destroy() {
        Node* cur = root_;
        while (cur != nullptr) {
            if (cur->left != nullptr) {
                Node* l = cur->left;
                cur->left = l->right;
                l->right = cur;
                cur = l;
            } else {
                Node* r = cur->right;
                memSub(sizeof(Node) + strExtra(cur->key));
                delete cur;
                cur = r;
            }
        }
        root_ = nullptr;
    }

public:
    BST() : root_(nullptr), count_(0) {}
    ~BST() { destroy(); }
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    // Average O(log N), worst case O(N) (sorted input makes a chain).
    void insert(const std::string& name) {
        std::string key = phoneticKey(name);
        count_++;
        if (root_ == nullptr) {
            root_ = new Node(key);
            memAdd(sizeof(Node) + strExtra(key));
            root_->bucket.push_back(name);
            return;
        }
        Node* cur = root_;
        while (true) {
            if (key == cur->key) {
                cur->bucket.push_back(name);
                return;
            }
            Node*& next = (key < cur->key) ? cur->left : cur->right;
            if (next == nullptr) {
                next = new Node(key);
                memAdd(sizeof(Node) + strExtra(key));
                next->bucket.push_back(name);
                return;
            }
            cur = next;
        }
    }

    // O(height) to find the node, then O(bucket * L^2) to verify.
    void search(const std::string& query, int k, DynArray<std::string>& out) const {
        std::string key = phoneticKey(query);
        Node* cur = root_;
        while (cur != nullptr) {
            if (key == cur->key) {
                for (size_t i = 0; i < cur->bucket.size(); i++)
                    if (levenshtein(query, cur->bucket[i]) <= k)
                        out.push_back(cur->bucket[i]);
                return;
            }
            cur = (key < cur->key) ? cur->left : cur->right;
        }
    }

    // Height by level-order traversal with our own queue (no recursion).
    size_t height() const {
        if (root_ == nullptr) return 0;
        DynArray<Node*> level;
        level.push_back(root_);
        size_t h = 0;
        while (level.size() > 0) {
            DynArray<Node*> nextLevel;
            for (size_t i = 0; i < level.size(); i++) {
                if (level[i]->left) nextLevel.push_back(level[i]->left);
                if (level[i]->right) nextLevel.push_back(level[i]->right);
            }
            h++;
            level.swap(nextLevel);
        }
        return h;
    }

    size_t size() const { return count_; }
};

#endif
