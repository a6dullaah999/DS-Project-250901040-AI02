#ifndef LEVENSHTEIN_H
#define LEVENSHTEIN_H

#include <string>
#include "dyn_array.h"

inline int min3(int a, int b, int c) {
    int m = a < b ? a : b;
    return m < c ? m : c;
}

// Edit distance using two rolling rows.
// Time O(n*m), space O(m).
inline int levenshtein(const std::string& a, const std::string& b) {
    size_t n = a.size();
    size_t m = b.size();

    DynArray<int> prev(m + 1, 0);
    DynArray<int> curr(m + 1, 0);

    // Distance from empty string to b[0..j) is j insertions.
    for (size_t j = 0; j <= m; j++) prev[j] = (int)j;

    for (size_t i = 1; i <= n; i++) {
        curr[0] = (int)i;  // a[0..i) to empty string: i deletions
        for (size_t j = 1; j <= m; j++) {
            int cost = (a[i - 1] == b[j - 1]) ? 0 : 1;
            curr[j] = min3(prev[j] + 1,          // delete
                           curr[j - 1] + 1,      // insert
                           prev[j - 1] + cost);  // substitute / match
        }
        prev.swap(curr);
    }
    return prev[m];
}

#endif
