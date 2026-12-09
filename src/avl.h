#ifndef AVL_H
#define AVL_H

#include <string>
#include "dyn_array.h"
#include "levenshtein.h"
#include "phonetic.h"
#include "mem_track.h"

// Self-balancing AVL tree keyed by phonetic code.
// Same bucket idea as the BST; adds height tracking and rotations.
class AVL {
    struct Node {
        std::string key;
        DynArray<std::string> bucket;
        Node* left;
        Node* right;
        int height;  // height of this subtree (leaf = 1)
        Node(const std::string& k)
            : key(k), left(nullptr), right(nullptr), height(1) {}
    };

    Node* root_;
    size_t count_;

    static int h(Node* n) { return n ? n->height : 0; }
    static int maxi(int a, int b) { return a > b ? a : b; }
    static void update(Node* n) { n->height = 1 + maxi(h(n->left), h(n->right)); }
    static int balance(Node* n) { return n ? h(n->left) - h(n->right) : 0; }

    // Right rotation: y's left child x becomes the subtree root.
    // x's right subtree B becomes y's left subtree.
    static Node* rotateRight(Node* y) {
        Node* x = y->left;
        y->left = x->right;
        x->right = y;
        update(y);
        update(x);
        return x;  // new root of this subtree
    }

    // Left rotation: x's right child y becomes the subtree root.
    // y's left subtree B becomes x's right subtree.
    static Node* rotateLeft(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        y->left = x;
        update(x);
        update(y);
        return y;
    }

    // Recomputes height and fixes imbalance at n. Returns new subtree root.
    static Node* rebalance(Node* n) {
        update(n);
        int b = balance(n);
        if (b > 1) {                                   // left-heavy
            if (balance(n->left) < 0)                  // left-right case
                n->left = rotateLeft(n->left);
            return rotateRight(n);                     // left-left case
        }
        if (b < -1) {                                  // right-heavy
            if (balance(n->right) > 0)                 // right-left case
                n->right = rotateRight(n->right);
            return rotateLeft(n);                      // right-right case
        }
        return n;
    }

    static Node* insertNode(Node* n, const std::string& key, const std::string& name) {
        if (n == nullptr) {
            Node* fresh = new Node(key);
            memAdd(sizeof(Node) + strExtra(key));
            fresh->bucket.push_back(name);
            return fresh;
        }
        if (key == n->key) {
            n->bucket.push_back(name);  // same key: no shape change
            return n;
        }
        if (key < n->key) n->left = insertNode(n->left, key, name);
        else              n->right = insertNode(n->right, key, name);
        return rebalance(n);
    }

    static void destroy(Node* n) {
        if (n == nullptr) return;
        destroy(n->left);
        destroy(n->right);
        memSub(sizeof(Node) + strExtra(n->key));
        delete n;
    }

public:
    AVL() : root_(nullptr), count_(0) {}
    ~AVL() { destroy(root_); }
    AVL(const AVL&) = delete;
    AVL& operator=(const AVL&) = delete;

    // O(log N) thanks to balancing.
    void insert(const std::string& name) {
        root_ = insertNode(root_, phoneticKey(name), name);
        count_++;
    }

    // O(log N) to find the node, then O(bucket * L^2) to verify.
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

    size_t height() const { return (size_t)h(root_); }
    size_t size() const { return count_; }
};

#endif
