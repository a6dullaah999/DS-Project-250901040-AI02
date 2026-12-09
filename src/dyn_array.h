#ifndef DYN_ARRAY_H
#define DYN_ARRAY_H

#include <cstddef>
#include "mem_track.h"

// Our own growable array. Replaces std::vector.
// Idea: keep a raw array; when it is full, allocate one twice as big,
// copy everything over, and free the old one (amortised O(1) push_back).
template <typename T>
class DynArray {
    T* data_;
    size_t size_;
    size_t cap_;

    void grow(size_t newCap) {
        T* fresh = new T[newCap];
        memAdd(newCap * sizeof(T));
        for (size_t i = 0; i < size_; i++) fresh[i] = data_[i];
        memSub(cap_ * sizeof(T));
        delete[] data_;
        data_ = fresh;
        cap_ = newCap;
    }

public:
    DynArray() : data_(nullptr), size_(0), cap_(0) {}

    DynArray(size_t n, const T& fill) : data_(new T[n]), size_(n), cap_(n) {
        memAdd(n * sizeof(T));
        for (size_t i = 0; i < n; i++) data_[i] = fill;
    }

    ~DynArray() {
        memSub(cap_ * sizeof(T));
        delete[] data_;
    }

    // Copying is disabled so two arrays never free the same memory.
    DynArray(const DynArray&) = delete;
    DynArray& operator=(const DynArray&) = delete;

    void push_back(const T& value) {
        if (size_ == cap_) grow(cap_ == 0 ? 4 : cap_ * 2);
        data_[size_++] = value;
    }

    T& operator[](size_t i) { return data_[i]; }
    const T& operator[](size_t i) const { return data_[i]; }

    size_t size() const { return size_; }
    size_t capacity() const { return cap_; }

    // Swap contents in O(1) by swapping pointers.
    void swap(DynArray& other) {
        T* d = data_;      data_ = other.data_;   other.data_ = d;
        size_t s = size_;  size_ = other.size_;   other.size_ = s;
        size_t c = cap_;   cap_ = other.cap_;     other.cap_ = c;
    }
};

#endif