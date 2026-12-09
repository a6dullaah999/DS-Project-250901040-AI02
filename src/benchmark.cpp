#include <iostream>
#include <fstream>
#include <string>
#include "mem_track.h"
#include "bench_util.h"
#include "linked_list.h"
#include "bst.h"
#include "avl.h"

template <typename S>
void buildStructure(S& s, const DynArray<std::string>& names, size_t n,
                    double& ms, double& memMB, double& peakMB) {
    size_t before = g_cur;
    g_peak = g_cur;
    Clock::time_point t0 = Clock::now();
    for (size_t i = 0; i < n; i++) s.insert(names[i]);
    ms = msSince(t0);
    memMB = (double)(g_cur - before) / 1048576.0;
    peakMB = (double)(g_peak - before) / 1048576.0;
}

template <typename S>
void timeQueries(const S& s, const DynArray<std::string>& qs, int k,
                 double& avgMs, size_t& totalHits) {
    totalHits = 0;
    Clock::time_point t0 = Clock::now();
    for (size_t i = 0; i < qs.size(); i++) {
        DynArray<std::string> out;
        s.search(qs[i], k, out);
        totalHits += out.size();
    }
    avgMs = msSince(t0) / (double)qs.size();
}

int main() {
    const size_t sizes[4] = {10000, 25000, 50000, 100000};
    const size_t Q = 100;
    const char* qsetName[2] = {"vowel", "typo"};

    std::ofstream fb("benchmarks/results_build.csv");
    std::ofstream fq("benchmarks/results_query.csv");
    if (!fb || !fq) { std::cout << "cannot open CSV files\n"; return 1; }
    fb << "n,structure,build_ms,mem_mb,peak_mb,height\n";
    fq << "n,structure,qset,k,avg_query_ms,recall\n";

    for (int si = 0; si < 4; si++) {
        size_t n = sizes[si];
        std::cout << "N = " << n << " ..." << std::endl;

        DynArray<std::string> names;
        loadNames("data/names_" + std::to_string(n) + ".txt", names);
        if (names.size() < n) {
            std::cout << "data file missing or short\n";
            return 1;
        }

        DynArray<std::string> qs[2];
        makeQueries(names, Q, 0, 111, qs[0]);
        makeQueries(names, Q, 1, 222, qs[1]);

        LinkedList list;
        BST bst;
        AVL avl;
        double ms, mem, peak;

        buildStructure(list, names, n, ms, mem, peak);
        fb << n << ",list," << ms << "," << mem << "," << peak << ",0\n";
        buildStructure(bst, names, n, ms, mem, peak);
        fb << n << ",bst," << ms << "," << mem << "," << peak << "," << bst.height() << "\n";
        buildStructure(avl, names, n, ms, mem, peak);
        fb << n << ",avl," << ms << "," << mem << "," << peak << "," << avl.height() << "\n";

        for (int qi = 0; qi < 2; qi++) {
            for (int k = 1; k <= 3; k++) {
                double tl, tb, ta;
                size_t hl, hb, ha;
                timeQueries(list, qs[qi], k, tl, hl);
                timeQueries(bst, qs[qi], k, tb, hb);
                timeQueries(avl, qs[qi], k, ta, ha);
                double rb = hl == 0 ? 1.0 : (double)hb / (double)hl;
                double ra = hl == 0 ? 1.0 : (double)ha / (double)hl;
                fq << n << ",list," << qsetName[qi] << "," << k << "," << tl << ",1\n";
                fq << n << ",bst," << qsetName[qi] << "," << k << "," << tb << "," << rb << "\n";
                fq << n << ",avl," << qsetName[qi] << "," << k << "," << ta << "," << ra << "\n";
            }
        }
        fb.flush();
        fq.flush();
    }
    std::cout << "done. see benchmarks/results_*.csv\n";
    return 0;
}