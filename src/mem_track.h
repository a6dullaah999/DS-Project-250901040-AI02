#ifndef MEM_TRACK_H
#define MEM_TRACK_H

#include <cstddef>
#include <string>

// Simple byte counter. Our own classes call memAdd/memSub when they
// allocate or free. No global new/delete replacement, so it is safe.
static size_t g_cur = 0;   // bytes currently counted
static size_t g_peak = 0;  // highest value g_cur has reached

inline void memAdd(size_t n) {
    g_cur += n;
    if (g_cur > g_peak) g_peak = g_cur;
}
inline void memSub(size_t n) { g_cur -= n; }

// Extra heap bytes for a long string (short ones are stored inside the object).
inline size_t strExtra(const std::string& s) {
    return s.size() > 15 ? s.size() + 1 : 0;
}

#endif