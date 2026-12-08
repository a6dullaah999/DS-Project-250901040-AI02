#ifndef PHONETIC_H
#define PHONETIC_H

#include <string>

inline bool isDropped(char c) {
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' ||
           c == 'h' || c == 'w' || c == 'y';
}

// Turns a name into a rough sound code. Spelling variants share one code.
// Time O(L), space O(L).
inline std::string phoneticKey(const std::string& name) {
    std::string key;
    for (size_t i = 0; i < name.size(); i++) {
        char c = name[i];
        if (c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a');  // lowercase
        if (c == ' ') {
            if (!key.empty() && key[key.size() - 1] != ' ') key += ' ';
            continue;
        }
        if (isDropped(c)) continue;
        if (!key.empty() && key[key.size() - 1] == c) continue;  // collapse repeats
        key += c;
    }
    while (!key.empty() && key[key.size() - 1] == ' ') key.erase(key.size() - 1);
    return key;
}

#endif
