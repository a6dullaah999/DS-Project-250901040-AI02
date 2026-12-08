#include <iostream>
#include <fstream>
#include <string>
#include "linked_list.h"

int main() {
    LinkedList list;
    std::ifstream in("data/names_10000.txt");
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty()) list.insert(line);
    }
    std::cout << "loaded " << list.size() << " names\n";

    DynArray<std::string> hits;
    list.search("muhammad khan", 1, hits);
    std::cout << "matches within k=1: " << hits.size() << "\n";
    for (size_t i = 0; i < hits.size() && i < 10; i++)
        std::cout << "  " << hits[i] << "\n";
    return 0;
}
