#include <iostream>
#include "levenshtein.h"

int main() {
    std::cout << levenshtein("kitten", "sitting") << " (expect 3)\n";
    std::cout << levenshtein("muhammad", "mohammad") << " (expect 1)\n";
    std::cout << levenshtein("", "abc") << " (expect 3)\n";
    std::cout << levenshtein("abc", "abc") << " (expect 0)\n";
    std::cout << levenshtein("ahmed", "ahmad") << " (expect 1)\n";
    return 0;
}
