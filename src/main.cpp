#include <iostream>
#include "phonetic.h"

int main() {
    std::cout << phoneticKey("muhammad khan") << " (expect md kn)\n";
    std::cout << phoneticKey("mohammad khan") << " (expect md kn)\n";
    std::cout << phoneticKey("muhammed kan") << " (expect md kn)\n";
    std::cout << phoneticKey("zafar") << " vs " << phoneticKey("jafar") << " (differ: a known miss)\n";
    return 0;
}
