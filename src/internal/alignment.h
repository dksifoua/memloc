#ifndef MEMLOC_INTERNAL_ALIGNMENT_H
#define MEMLOC_INTERNAL_ALIGNMENT_H

#include "internal/checked.h"

// ReSharper disable once CppRedundantInlineSpecifier
[[maybe_unused]] static inline bool align_up(size_t *out, const size_t n, const size_t alignment) {
    if (alignment == 0 || (alignment & (alignment - 1)) != 0) { return false; }

    const size_t mask = alignment - 1;
    if (!checked_add(out, n, mask)) { return false; }

    *out = *out & ~mask;
    return true;
}

// ReSharper disable once CppRedundantInlineSpecifier
[[maybe_unused]] static inline bool slice(unsigned char **out, unsigned char *base, const size_t capacity,
                                          const size_t offset, const size_t length) {
    if (capacity < offset || capacity - offset < length) { return false; }
    
    *out = base + offset;
    return true;
}

#endif
