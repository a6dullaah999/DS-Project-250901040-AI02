#include <iostream>
#include <fstream>
#include <string>
#include "bst.h"
#include "linked_list.h"

int main() {
    BST tree;
    LinkedList list;
    std::ifstream in("data/names_10000.txt");
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty()) { tree.insert(line); list.insert(line); }
    }
    std::cout << "loaded " << tree.size() << ", BST height " << tree.height() << "\n";

    DynArray<std::string> a, b;
    tree.search("muhammad khan", 1, a);
    list.search("muhammad khan", 1, b);
    std::cout << "BST matches: " << a.size() << ", list matches: " << b.size() << "\n";
    return 0;
}
