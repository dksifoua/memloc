#ifndef MEMLOC_INTERNAL_CHECKED_H
#define MEMLOC_INTERNAL_CHECKED_H

#include <stdckdint.h>
#include <stddef.h>

// ReSharper disable once CppRedundantInlineSpecifier
[[maybe_unused]] static inline bool checked_add(size_t *const out, const size_t a, const size_t b) {
    size_t temp_out;
    const bool success = !ckd_add(&temp_out, a, b);
    if (success) { *out = temp_out; }

    return success;
}

// ReSharper disable once CppRedundantInlineSpecifier
[[maybe_unused]] static inline bool checked_mul(size_t *const out, const size_t a, const size_t b) {
    size_t temp_out;
    const bool success = !ckd_mul(&temp_out, a, b);
    if (success) { *out = temp_out; }

    return success;
}

#endif
