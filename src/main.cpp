#include <iostream>
#include <fstream>
#include <string>
#include "bst.h"
#include "avl.h"
#include "linked_list.h"

int main() {
    // Random order (file order)
    {
        BST bst; AVL avl; LinkedList list;
        std::ifstream in("data/names_10000.txt");
        std::string line;
        while (std::getline(in, line))
            if (!line.empty()) { bst.insert(line); avl.insert(line); list.insert(line); }
        std::cout << "RANDOM  BST height " << bst.height()
                  << ", AVL height " << avl.height() << "\n";

        DynArray<std::string> a, b, c;
        bst.search("muhammad khan", 1, a);
        avl.search("muhammad khan", 1, b);
        list.search("muhammad khan", 1, c);
        std::cout << "matches: BST " << a.size() << ", AVL " << b.size()
                  << ", list " << c.size() << "\n";
    }
    // Sorted order: insert "aaa", "aab", ... so keys ascend
    {
        BST bst; AVL avl;
        for (int i = 0; i < 2000; i++) {
            std::string s;
            s += (char)('b' + (i / 676) % 20);
            s += (char)('b' + (i / 26) % 26);
            s += (char)('b' + i % 20);
            bst.insert(s);
            avl.insert(s);
        }
        std::cout << "SORTED  BST height " << bst.height()
                  << ", AVL height " << avl.height() << "\n";
    }
    return 0;
}
