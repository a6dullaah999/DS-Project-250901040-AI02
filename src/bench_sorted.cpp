#include <iostream>
#include <fstream>
#include <string>
#include "bench_util.h"
#include "bst.h"
#include "avl.h"

// Builds ascending keys using only letters that phoneticKey never drops or
// collapses (even positions from set A, odd from set B, so no repeats).
static std::string ascKey(size_t i) {
    const char* A = "bcdfgjklmn";  // 10 letters
    const char* B = "pqrstvxz";    // 8 letters
    std::string s(6, ' ');
    for (int pos = 5; pos >= 0; pos--) {
        if (pos % 2 == 0) { s[pos] = A[i % 10]; i /= 10; }
        else              { s[pos] = B[i % 8];  i /= 8; }
    }
    return s;
}

int main() {
    const size_t sizes[5] = {1000, 2000, 5000, 10000, 20000};
    std::ofstream f("benchmarks/results_sorted.csv");
    f << "n,structure,build_ms,height\n";
    for (int i = 0; i < 5; i++) {
        size_t n = sizes[i];
        {
            BST t;
            Clock::time_point t0 = Clock::now();
            for (size_t j = 0; j < n; j++) t.insert(ascKey(j));
            double ms = msSince(t0);
            f << n << ",bst," << ms << "," << t.height() << "\n";
            std::cout << "N=" << n << " BST " << ms << " ms, height " << t.height() << std::endl;
        }
        {
            AVL t;
            Clock::time_point t0 = Clock::now();
            for (size_t j = 0; j < n; j++) t.insert(ascKey(j));
            double ms = msSince(t0);
            f << n << ",avl," << ms << "," << t.height() << "\n";
            std::cout << "N=" << n << " AVL " << ms << " ms, height " << t.height() << std::endl;
        }
    }
    return 0;
}