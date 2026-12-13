#include <stdio.h>

int main() {
    printf("%ld\n", (long) __STDC_VERSION__);
    static_assert(__STDC_VERSION__ >= 202311L);
    
    return 0;
}
