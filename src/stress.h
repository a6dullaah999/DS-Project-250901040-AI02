#ifndef STRESS_H
#define STRESS_H

#include <iostream>
#include <fstream>
#include <string>
#include "bench_util.h"
#include "linked_list.h"
#include "bst.h"
#include "avl.h"

// Runs the same mixed operation list on one structure.
// type[i] == 0 means insert arg[i]; type[i] == 1 means search arg[i] with k=2.
template <typename S>
void runStress(const char* label, S& s, const DynArray<std::string>& base,
               size_t baseN, const DynArray<int>& type,
               const DynArray<std::string>& arg, std::ofstream& csv) {
    for (size_t i = 0; i < baseN; i++) s.insert(base[i]);

    size_t inserts = 0, searches = 0, hits = 0;
    Clock::time_point t0 = Clock::now();
    for (size_t i = 0; i < type.size(); i++) {
        if (type[i] == 0) {
            s.insert(arg[i]);
            inserts++;
        } else {
            DynArray<std::string> out;
            s.search(arg[i], 2, out);
            hits += out.size();
            searches++;
        }
    }
    double ms = msSince(t0);
    double opsPerSec = (double)type.size() / (ms / 1000.0);

    std::cout << label << ": " << type.size() << " ops (" << inserts
              << " inserts, " << searches << " searches) in " << ms
              << " ms = " << opsPerSec << " ops/sec, hits " << hits << std::endl;
    csv << label << "," << type.size() << "," << inserts << "," << searches
        << "," << ms << "," << opsPerSec << "," << hits << "\n";
}

// Preloads 10,000 names, then runs 10,000 mixed operations (about 30% searches)
// on the list, the BST and the AVL, using identical operations for each.
inline void stressTest() {
    DynArray<std::string> names;
    loadNames("data/names_25000.txt", names);
    if (names.size() < 20000) {
        std::cout << "data/names_25000.txt missing or short\n";
        return;
    }
    const size_t baseN = 10000, totalOps = 10000;

    // Search queries: vowel-swapped versions of preloaded names.
    DynArray<std::string> queries;
    {
        DynArray<std::string> pool;
        for (size_t i = 0; i < baseN; i++) pool.push_back(names[i]);
        makeQueries(pool, totalOps, 0, 333, queries);
    }

    DynArray<int> type;
    DynArray<std::string> arg;
    Rng rng(444);
    size_t nextInsert = baseN;
    for (size_t i = 0; i < totalOps; i++) {
        if (rng.next() % 10 < 3) {          // 30% searches
            type.push_back(1);
            arg.push_back(queries[i]);
        } else {                            // 70% inserts of new names
            type.push_back(0);
            arg.push_back(names[nextInsert++]);
        }
    }

    std::ofstream csv("benchmarks/results_stress.csv");
    csv << "structure,ops,inserts,searches,total_ms,ops_per_sec,hits\n";
    std::cout << "Stress test (this takes a few seconds)..." << std::endl;
    { LinkedList s; runStress("list", s, names, baseN, type, arg, csv); }
    { BST s;        runStress("bst",  s, names, baseN, type, arg, csv); }
    { AVL s;        runStress("avl",  s, names, baseN, type, arg, csv); }
    std::cout << "saved benchmarks/results_stress.csv\n";
}

#endif