#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    size_t size;
    unsigned int flags;
    unsigned char state;
} metadata_t;

int main() {
    const metadata_t metadata = {.size = 257, .flags = 5, .state = 2};

    constexpr size_t max_offset = 15;
    unsigned char buffer[sizeof(metadata) + max_offset];

    metadata_t recovered;
    size_t failures = 0;
    for (size_t offset = 0; offset <= max_offset; ++offset) {
        memcpy(buffer + offset, &metadata, sizeof(metadata));
        memcpy(&recovered, buffer + offset, sizeof(recovered));

        if (metadata.size != recovered.size) {
            fprintf(stderr, "Offset  %2zu: FAIL - size expected=%zu actual=%zu\n", offset, metadata.size,
                    recovered.size);
            failures += 1;
        }
        else if (metadata.flags != recovered.flags) {
            fprintf(stderr, "Offset  %2zu: FAIL - flags expected=%u actual=%u\n", offset, metadata.flags,
                    recovered.flags);
            failures += 1;
        }
        else if (metadata.state != recovered.state) {
            fprintf(stderr, "Offset  %2zu: FAIL - state expected=%hhu actual=%hhu\n", offset, metadata.state,
                    recovered.state);
            failures += 1;
        }
        else { printf("Offset  %2zu: PASS\n", offset); }
    }

    return failures > 0 ? EXIT_FAILURE : EXIT_SUCCESS;
}
