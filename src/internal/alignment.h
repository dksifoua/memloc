#ifndef MEMLOC_INTERNAL_ALIGNMENT_H
#define MEMLOC_INTERNAL_ALIGNMENT_H

#include "checked.h"

// ReSharper disable once CppRedundantInlineSpecifier
[[maybe_unused]] static inline bool align_up(size_t *out, const size_t n, const size_t alignment) {
    if (alignment == 0 || (alignment & (alignment - 1)) != 0) { return false; }

    const size_t mask = alignment - 1;
    if (!checked_add(out, n, mask)) { return false; }

    *out = *out & ~mask;
    return true;
}

#endif
