#ifndef BENCH_UTIL_H
#define BENCH_UTIL_H

#include <string>
#include <fstream>
#include <chrono>
#include "dyn_array.h"

typedef std::chrono::steady_clock Clock;

inline double msSince(Clock::time_point t0) {
    return std::chrono::duration<double, std::milli>(Clock::now() - t0).count();
}

// Tiny deterministic random generator (xorshift), so runs are repeatable.
struct Rng {
    unsigned long long s;
    Rng(unsigned long long seed) : s(seed) {}
    unsigned next() {
        s ^= s << 13; s ^= s >> 7; s ^= s << 17;
        return (unsigned)(s >> 11);
    }
};

inline void loadNames(const std::string& path, DynArray<std::string>& out) {
    std::ifstream in(path);
    std::string line;
    while (std::getline(in, line))
        if (!line.empty()) out.push_back(line);
}

// mode 0: swap one vowel for another. mode 1: replace one random letter.
inline void makeQueries(const DynArray<std::string>& names, size_t count, int mode,
                        unsigned long long seed, DynArray<std::string>& out) {
    Rng rng(seed);
    const char* V = "aeiou";
    for (size_t i = 0; i < count; i++) {
        std::string q = names[rng.next() % names.size()];
        for (int tries = 0; tries < 30; tries++) {
            size_t p = rng.next() % q.size();
            char c = q[p];
            bool isVowel = (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u');
            if (mode == 0 && isVowel) {
                char r;
                do { r = V[rng.next() % 5]; } while (r == c);
                q[p] = r;
                break;
            }
            if (mode == 1 && c != ' ') {
                char r;
                do { r = (char)('a' + rng.next() % 26); } while (r == c);
                q[p] = r;
                break;
            }
        }
        out.push_back(q);
    }
}

#endif