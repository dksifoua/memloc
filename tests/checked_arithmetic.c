#include "internal/checked.h"

#include <stdckdint.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static constexpr size_t values[] = {
    0,
    1,
    2,
    SIZE_MAX / 2 - 1,
    SIZE_MAX / 2,
    SIZE_MAX / 2 + 1,
    SIZE_MAX - 1,
    SIZE_MAX
};

static bool test_checked_mul_u8();
static bool test_checked_add();
static bool test_checked_mul();

int main() {
    const bool checked_mul_u8_passed = test_checked_mul_u8();
    const bool checked_add_passed = test_checked_add();
    const bool checked_mul_passed = test_checked_mul();
    return checked_mul_u8_passed && checked_add_passed && checked_mul_passed
        ? EXIT_SUCCESS
        : EXIT_FAILURE;
}

typedef struct {
    size_t total_cases;
    size_t successful_operations;
    size_t overflowed_operations;
    size_t incorrect_classifications;
    size_t incorrect_results_on_success;
    size_t modified_outputs_on_failure;
} stats_t;

static void print_stats(const stats_t stats, const char *op_name, const char *type_name) {
    printf("\nChecked %s (%s)\n\n", op_name, type_name);
    printf("%-30s: %zu\n", "Total Cases", stats.total_cases);
    printf("%-30s: %zu\n", "Successful Operations", stats.successful_operations);
    printf("%-30s: %zu\n\n", "Overflowed Operations", stats.overflowed_operations);
    printf("%-30s: %zu\n", "Incorrect Classification", stats.incorrect_classifications);
    printf("%-30s: %zu\n", "Incorrect Results on Success", stats.incorrect_results_on_success);
    printf("%-30s: %zu\n\n", "Modified Outputs on Failure", stats.modified_outputs_on_failure);
}

static bool check_stats(const stats_t stats, const size_t count) {
    if (stats.total_cases != count * count
        || stats.total_cases != (stats.successful_operations + stats.overflowed_operations)
        || stats.incorrect_classifications > 0
        || stats.incorrect_results_on_success > 0
        || stats.modified_outputs_on_failure > 0
    ) {
        printf("Result: FAIL\n");
        return false;
    }

    printf("Result: PASS\n");
    return true;
}

bool test_checked_mul() {
    stats_t stats = {0};

    constexpr size_t count = sizeof(values) / sizeof(values[0]);
    for (size_t i = 0; i < count; ++i) {
        for (size_t j = 0; j < count; ++j) {
            const size_t a = values[i];
            const size_t b = values[j];

            const bool expected_success = b == 0 || a <= SIZE_MAX / b;

            if (expected_success) { stats.successful_operations += 1; }
            else { stats.overflowed_operations += 1; }

            constexpr size_t result = 37;
            size_t actual_product = result;
            const bool actual_success = checked_mul(&actual_product, a, b);

            if (expected_success != actual_success) { stats.incorrect_classifications += 1; }
            if (expected_success && a * b != actual_product) { stats.incorrect_results_on_success += 1; }
            if (!expected_success && actual_product != result) { stats.modified_outputs_on_failure += 1; }

            stats.total_cases += 1;
        }
    }

    print_stats(stats, "Multiplication", "size_t");
    return check_stats(stats, count);
}

bool test_checked_add() {
    stats_t stats = {0};

    constexpr size_t count = sizeof(values) / sizeof(values[0]);
    for (size_t i = 0; i < count; ++i) {
        for (size_t j = 0; j < count; ++j) {
            const size_t a = values[i];
            const size_t b = values[j];

            const bool expected_success = a <= SIZE_MAX - b;

            if (expected_success) { stats.successful_operations += 1; }
            else { stats.overflowed_operations += 1; }

            constexpr size_t result = 37;
            size_t actual_product = result;
            const bool actual_success = checked_add(&actual_product, a, b);

            if (expected_success != actual_success) { stats.incorrect_classifications += 1; }
            if (expected_success && a + b != actual_product) { stats.incorrect_results_on_success += 1; }
            if (!expected_success && actual_product != result) { stats.modified_outputs_on_failure += 1; }

            stats.total_cases += 1;
        }
    }

    print_stats(stats, "Addition", "size_t");
    return check_stats(stats, count);
}

static bool checked_mul_u8(uint8_t *out, const uint8_t a, const uint8_t b) {
    uint8_t temp_out;
    const bool success = !ckd_mul(&temp_out, a, b);
    if (success) { *out = temp_out; }

    return success;
}

bool test_checked_mul_u8() {
    stats_t stats = {0};

    for (unsigned int a = 0; a <= UINT8_MAX; ++a) {
        for (unsigned int b = 0; b <= UINT8_MAX; ++b) {
            const uint16_t expected_product = (uint16_t) (a * b);
            const bool expected_success = expected_product <= UINT8_MAX;

            if (expected_success) { stats.successful_operations += 1; }
            else { stats.overflowed_operations += 1; }

            constexpr uint8_t result = 37;
            uint8_t actual_product = result;
            const bool actual_success = checked_mul_u8(&actual_product, (uint8_t) a, (uint8_t) b);

            if (expected_success != actual_success) { stats.incorrect_classifications += 1; }
            if (expected_success && expected_product != actual_product) { stats.incorrect_results_on_success += 1; }
            if (!expected_success && actual_product != result) { stats.modified_outputs_on_failure += 1; }

            stats.total_cases += 1;
        }
    }

    print_stats(stats, "Multiplication", "uint8_t");
    return check_stats(stats, UINT8_MAX + 1);
}
