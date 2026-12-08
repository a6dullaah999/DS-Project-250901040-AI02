#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <string>
#include "dyn_array.h"
#include "levenshtein.h"

// Singly linked list of names. Baseline and ground truth.
class LinkedList {
    struct Node {
        std::string name;
        Node* next;
        Node(const std::string& n, Node* nx) : name(n), next(nx) {}
    };

    Node* head_;
    size_t count_;

public:
    LinkedList() : head_(nullptr), count_(0) {}

    ~LinkedList() {
        while (head_ != nullptr) {
            Node* nxt = head_->next;
            delete head_;
            head_ = nxt;
        }
    }

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    // Insert at head: O(1).
    void insert(const std::string& name) {
        head_ = new Node(name, head_);
        count_++;
    }

    // Full scan: O(N * L^2). Appends every match to 'out'.
    void search(const std::string& query, int k, DynArray<std::string>& out) const {
        for (Node* cur = head_; cur != nullptr; cur = cur->next) {
            if (levenshtein(query, cur->name) <= k) out.push_back(cur->name);
        }
    }

    size_t size() const { return count_; }
};

#endif
