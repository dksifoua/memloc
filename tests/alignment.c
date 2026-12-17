#include "internal/alignment.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    size_t input;
    size_t alignment;
    bool expected_success;
    size_t expected_output;
} test_case_t;

static constexpr size_t sentinel = 37;

static constexpr test_case_t test_cases[] = {
    { .input = 0, .alignment = 1, .expected_success = true, .expected_output = 0 },
    { .input = 15, .alignment = 16, .expected_success = true, .expected_output = 16 },
    { .input = 16, .alignment = 16, .expected_success = true, .expected_output = 16 },
    { .input = 17, .alignment = 16, .expected_success = true, .expected_output = 32 },
    { .input = 17, .alignment = 0, .expected_success = false, .expected_output = sentinel },
    { .input = 17, .alignment = 3, .expected_success = false, .expected_output = sentinel },
    { .input = SIZE_MAX - 63, .alignment = 64, .expected_success = true, .expected_output = SIZE_MAX - 63 },
    { .input = SIZE_MAX - 62, .alignment = 64, .expected_success = false, .expected_output = sentinel },
};
static constexpr size_t test_case_size = sizeof(test_cases) / sizeof(test_cases[0]);

int main() {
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
    
    if (test_case_failed) {
        printf("\nResult: FAIL\n");
        return EXIT_FAILURE;
    }
    
    printf("\nResult: PASS\n");
    return EXIT_SUCCESS;
}
