#include "memloc/memloc.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(const int argc, char* argv[]) {
    if (argc != 2) {
        printf("Accept exactly one command-line argument.\n");
        return EXIT_FAILURE;
    }

    const char* expected_version = argv[1];
    const char* actual_version = memloc_version();
    if (actual_version == nullptr) {
        printf("MemLoc actual version undefined!");
        return EXIT_FAILURE;
    }

    if (strcmp(expected_version, actual_version) != 0) {
        printf("MemLoc version mismatched\n");
        printf("Expected: [%s] - Actual: [%s]\n", expected_version, actual_version);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
