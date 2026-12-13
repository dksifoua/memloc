#include <stdckdint.h>
#include <stddef.h>
#include <stdint.h>

int main() {
    size_t result;
    return ckd_add(&result, SIZE_MAX, (size_t) 1) ? 0 : 1;
}
