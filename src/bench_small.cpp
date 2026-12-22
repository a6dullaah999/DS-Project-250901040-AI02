#include <iostream>
#include <fstream>
#include <string>
#include "bench_util.h"
#include "linked_list.h"
#include "bst.h"
#include "avl.h"

// Average time per query in microseconds. The query set is repeated
// 'reps' times so the total is long enough to measure reliably.
template <typename S>
double perQueryUs(const S& s, const DynArray<std::string>& qs, int k, int reps) {
    size_t hits = 0;
    Clock::time_point t0 = Clock::now();
    for (int r = 0; r < reps; r++) {
        for (size_t i = 0; i < qs.size(); i++) {
            DynArray<std::string> out;
            s.search(qs[i], k, out);
            hits += out.size();
        }
    }
    double ms = msSince(t0);
    if (hits == (size_t)-1) std::cout << "";  // stops the optimiser removing the loop
    return ms * 1000.0 / ((double)reps * (double)qs.size());
}

int main() {
    const size_t sizes[8] = {10, 25, 50, 100, 250, 500, 1000, 5000};
    DynArray<std::string> all;
    loadNames("data/names_10000.txt", all);
    if (all.size() < 5000) { std::cout << "data/names_10000.txt missing\n"; return 1; }

    std::ofstream f("benchmarks/results_small.csv");
    f << "n,structure,k,avg_query_us\n";

    for (int si = 0; si < 8; si++) {
        size_t n = sizes[si];
        DynArray<std::string> names;
        for (size_t j = 0; j < n; j++) names.push_back(all[j]);
        DynArray<std::string> qs;
        makeQueries(names, 50, 0, 555, qs);

        LinkedList list; BST bst; AVL avl;
        for (size_t j = 0; j < n; j++) {
            list.insert(names[j]); bst.insert(names[j]); avl.insert(names[j]);
        }
        int reps = (int)(200000 / n);
        if (reps < 20) reps = 20;

        for (int k = 1; k <= 3; k++) {
            double tl = perQueryUs(list, qs, k, reps);
            double tb = perQueryUs(bst, qs, k, reps);
            double ta = perQueryUs(avl, qs, k, reps);
            f << n << ",list," << k << "," << tl << "\n";
            f << n << ",bst," << k << "," << tb << "\n";
            f << n << ",avl," << k << "," << ta << "\n";
            std::cout << "N=" << n << " k=" << k << "  list " << tl
                      << " us, BST " << tb << " us, AVL " << ta << " us" << std::endl;
        }
        f.flush();
    }
    return 0;
}