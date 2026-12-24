#include "internal/alignment.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static bool test_align_up();
static bool test_slice();

int main() { return test_align_up() && test_slice() ? EXIT_SUCCESS : EXIT_FAILURE; }

bool test_slice() {
    unsigned char sentinel = 0;
    unsigned char region[32] = { 0 };

    typedef struct {
        size_t capacity;
        size_t offset;
        size_t length;
        bool expected_success;
        const unsigned char *expected_output;
    } test_case_t;

    const test_case_t test_cases[] = {
        { .capacity = 32, .offset = 0, .length = 32, .expected_success = true, .expected_output = region },
        { .capacity = 32, .offset = 8, .length = 16, .expected_success = true, .expected_output = region + 8 },
        { .capacity = 32, .offset = 31, .length = 1, .expected_success = true, .expected_output = region + 31 },
        { .capacity = 32, .offset = 31, .length = 2, .expected_success = false, .expected_output = &sentinel },
        { .capacity = 32, .offset = 32, .length = 0, .expected_success = true, .expected_output = region + 32 },
        { .capacity = 32, .offset = 32, .length = 1, .expected_success = false, .expected_output = &sentinel },
        { .capacity = 32, .offset = 33, .length = 0, .expected_success = false, .expected_output = &sentinel },
        { .capacity = 32, .offset = SIZE_MAX, .length = 2, .expected_success = false, .expected_output = &sentinel },
        { .capacity = 32, .offset = 1, .length = SIZE_MAX, .expected_success = false, .expected_output = &sentinel },
    };
    constexpr size_t test_case_size = sizeof(test_cases) / sizeof(test_cases[0]);

    bool test_case_failed = false;
    for (size_t i = 0; i < test_case_size; ++i) {
        unsigned char *actual_output = &sentinel;
        const bool actual_success = slice(&actual_output, region, test_cases[i].capacity, test_cases[i].offset,
                                          test_cases[i].length);
        if (test_cases[i].expected_success != actual_success || test_cases[i].expected_output != actual_output) {
            test_case_failed = true;
            printf("Capacity = %zu - Offset = %zu - Length = %zu\n", test_cases[i].capacity, test_cases[i].offset,
                   test_cases[i].length);
            printf("\tExpected Success = %d - Actual Success = %d\n", test_cases[i].expected_success, actual_success);
            printf("\tExpected Output = %p - Actual Output = %p\n", (void *) test_cases[i].expected_output,
                   (void *) actual_output);
        }
    }

    if (test_case_failed) { printf("\nResult: FAIL\n"); }
    else { printf("\nResult: PASS\n"); }

    return !test_case_failed;
}

bool test_align_up() {
    constexpr size_t sentinel = 37;

    typedef struct {
        size_t input;
        size_t alignment;
        bool expected_success;
        size_t expected_output;
    } test_case_t;

    constexpr test_case_t test_cases[] = {
        { .input = 0, .alignment = 1, .expected_success = true, .expected_output = 0 },
        { .input = 15, .alignment = 16, .expected_success = true, .expected_output = 16 },
        { .input = 16, .alignment = 16, .expected_success = true, .expected_output = 16 },
        { .input = 17, .alignment = 16, .expected_success = true, .expected_output = 32 },
        { .input = 17, .alignment = 0, .expected_success = false, .expected_output = sentinel },
        { .input = 17, .alignment = 3, .expected_success = false, .expected_output = sentinel },
        { .input = SIZE_MAX - 63, .alignment = 64, .expected_success = true, .expected_output = SIZE_MAX - 63 },
        { .input = SIZE_MAX - 62, .alignment = 64, .expected_success = false, .expected_output = sentinel },
    };
    constexpr size_t test_case_size = sizeof(test_cases) / sizeof(test_cases[0]);

    bool test_case_failed = false;
    for (size_t i = 0; i < test_case_size; ++i) {
        size_t actual_output = sentinel;
        const bool actual_success = align_up(&actual_output, test_cases[i].input, test_cases[i].alignment);
        if (test_cases[i].expected_success != actual_success || test_cases[i].expected_output != actual_output) {
            test_case_failed = true;
            printf("Input = %zu - Alignment = %zu\n", test_cases[i].input, test_cases[i].alignment);
            printf("\tExpected Success = %u - Actual Success = %u\n", test_cases[i].expected_success, actual_success);
            printf("\tExpected Output = %zu - Actual Output = %zu\n", test_cases[i].expected_output, actual_output);
        }
    }

    if (test_case_failed) { printf("\nResult: FAIL\n"); }
    else { printf("\nResult: PASS\n"); }

    return !test_case_failed;
}
