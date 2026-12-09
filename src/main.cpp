#include <iostream>
#include <string>
#include <cstdlib>
#include "mem_track.h"
#include "bench_util.h"
#include "linked_list.h"
#include "bst.h"
#include "avl.h"
#include "stress.h"

template <typename S>
void showQuery(const char* label, const S& s, const std::string& q, int k,
               bool listMatches) {
    DynArray<std::string> out;
    Clock::time_point t0 = Clock::now();
    s.search(q, k, out);
    double ms = msSince(t0);
    std::cout << label << ": " << out.size() << " matches in " << ms << " ms\n";
    if (listMatches) {
        for (size_t i = 0; i < out.size() && i < 10; i++)
            std::cout << "    " << out[i] << "\n";
        if (out.size() > 10) std::cout << "    ... and " << out.size() - 10 << " more\n";
    }
}

int main() {
    LinkedList* list = nullptr;
    BST* bst = nullptr;
    AVL* avl = nullptr;
    std::string cmd;

    while (true) {
        std::cout << "\n=== Fuzzy Roman-Urdu Name Search ===\n"
                  << "1) Load dataset\n2) Fuzzy query\n3) Stress test (10,000 mixed ops)\n"
                  << "4) Exit\n> ";
        if (!std::getline(std::cin, cmd)) break;

        if (cmd == "1") {
            std::cout << "Size (10000, 25000, 50000, 100000): ";
            std::string n;
            std::getline(std::cin, n);
            DynArray<std::string> names;
            loadNames("data/names_" + n + ".txt", names);
            if (names.size() == 0) { std::cout << "file not found\n"; continue; }
            delete list; delete bst; delete avl;
            list = new LinkedList(); bst = new BST(); avl = new AVL();
            Clock::time_point t0 = Clock::now();
            for (size_t i = 0; i < names.size(); i++) list->insert(names[i]);
            std::cout << "list built in " << msSince(t0) << " ms\n";
            t0 = Clock::now();
            for (size_t i = 0; i < names.size(); i++) bst->insert(names[i]);
            std::cout << "BST  built in " << msSince(t0) << " ms, height " << bst->height() << "\n";
            t0 = Clock::now();
            for (size_t i = 0; i < names.size(); i++) avl->insert(names[i]);
            std::cout << "AVL  built in " << msSince(t0) << " ms, height " << avl->height() << "\n";
            std::cout << "loaded " << names.size() << " names\n";
        } else if (cmd == "2") {
            if (list == nullptr) { std::cout << "load a dataset first (option 1)\n"; continue; }
            std::string q, ks;
            std::cout << "Name (lowercase, e.g. muhammad khan): ";
            std::getline(std::cin, q);
            std::cout << "k (1, 2 or 3): ";
            std::getline(std::cin, ks);
            int k = std::atoi(ks.c_str());
            if (q.empty() || k < 0) { std::cout << "invalid input\n"; continue; }
            showQuery("list", *list, q, k, false);
            showQuery("BST ", *bst, q, k, false);
            showQuery("AVL ", *avl, q, k, true);
        } else if (cmd == "3") {
            stressTest();
        } else if (cmd == "4") {
            break;
        }
    }
    delete list; delete bst; delete avl;
    return 0;
}