#include "statdata.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sys/time.h>
#include <unistd.h>
#include <sys/wait.h>


const StatData case_1_in_a[2] = {
    {.id = 90889, .count = 13, .cost = 3.567, .primary = 0, .mode = 3},
    {.id = 90089, .count = 1, .cost = 88.90, .primary = 1, .mode = 0}
};

const StatData case_1_in_b[2] = {
    {.id = 90089, .count = 13, .cost = 0.011, .primary = 0, .mode = 2},
    {.id = 90189, .count = 1000, .cost = 1.00003, .primary = 1, .mode = 2}
};

const StatData case_1_out[3] = {
    {.id = 90189, .count = 1000, .cost = 1.00003, .primary = 1, .mode = 2},
    {.id = 90889, .count = 13, .cost = 3.567, .primary = 0, .mode = 3},
    {.id = 90089, .count = 14, .cost = 88.911, .primary = 0, .mode = 2}
};

const StatData case_2_in_a[3] = {
    {.id = 100, .count = 5, .cost = 10.5, .primary = 1, .mode = 1},
    {.id = 200, .count = 10, .cost = 5.2, .primary = 0, .mode = 2},
    {.id = 100, .count = 3, .cost = 2.3, .primary = 1, .mode = 3}
};

const StatData case_2_in_b[2] = {
    {.id = 200, .count = 5, .cost = 1.1, .primary = 1, .mode = 1},
    {.id = 300, .count = 1, .cost = 100.0, .primary = 0, .mode = 7}
};

const StatData case_2_out[3] = {
    {.id = 200, .count = 15, .cost = 6.3, .primary = 0, .mode = 2},
    {.id = 100, .count = 8, .cost = 12.8, .primary = 1, .mode = 3},
    {.id = 300, .count = 1, .cost = 100.0, .primary = 0, .mode = 7}
};


const StatData case_3_in_a[0] = {};
const StatData case_3_in_b[1] = {
    {.id = 42, .count = 1, .cost = 1.0, .primary = 1, .mode = 0}
};
const StatData case_3_out[1] = {
    {.id = 42, .count = 1, .cost = 1.0, .primary = 1, .mode = 0}
};

int compare_statdata(const StatData *a, const StatData *b) {
    if (a->id != b->id) return 0;
    if (a->count != b->count) return 0;
    if (fabsf(a->cost - b->cost) > 0.0001) return 0;
    if (a->primary != b->primary) return 0;
    if (a->mode != b->mode) return 0;
    return 1;
}

int run_tool(const char *input1, const char *input2, const char *output) {
    pid_t pid = fork();
    
    if (pid < 0) {
        fprintf(stderr, "Fork failed\n");
        return -1;
    }
    
    if (pid == 0) {
        execl("./statdata_tool", "statdata_tool", input1, input2, output, NULL);
        fprintf(stderr, "Exec failed\n");
        exit(1);
    }
    
    int status;
    waitpid(pid, &status, 0);
    
    if (WIFEXITED(status)) {
        return WEXITSTATUS(status);
    }
    
    return -1;
}

long long get_time_us() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (long long)tv.tv_sec * 1000000 + tv.tv_usec;
}

int run_test(const char *test_name,
             const StatData *in_a, size_t len_a,
             const StatData *in_b, size_t len_b,
             const StatData *expected, size_t expected_len) {
    
    printf("Running test: %s... ", test_name);
    fflush(stdout);
    
    char file_a[64], file_b[64], file_out[64];
    snprintf(file_a, sizeof(file_a), "/tmp/test_%s_a.dat", test_name);
    snprintf(file_b, sizeof(file_b), "/tmp/test_%s_b.dat", test_name);
    snprintf(file_out, sizeof(file_out), "/tmp/test_%s_out.dat", test_name);
    
    if (StoreDump(file_a, in_a, len_a) != 0) {
        fprintf(stderr, "FAILED: cannot create input file A\n");
        return 0;
    }
    
    if (StoreDump(file_b, in_b, len_b) != 0) {
        fprintf(stderr, "FAILED: cannot create input file B\n");
        unlink(file_a);
        return 0;
    }
    
    long long start_time = get_time_us();
    int ret = run_tool(file_a, file_b, file_out);
    long long end_time = get_time_us();
    long long elapsed_us = end_time - start_time;
    
    if (ret != 0) {
        fprintf(stderr, "FAILED: tool returned %d\n", ret);
        unlink(file_a);
        unlink(file_b);
        return 0;
    }
    
    StatDataArray result = LoadDump(file_out);
    if (!result.data && expected_len > 0) {
        fprintf(stderr, "FAILED: cannot read output file\n");
        unlink(file_a);
        unlink(file_b);
        unlink(file_out);
        return 0;
    }
    
    if (result.length != expected_len) {
        fprintf(stderr, "FAILED: length mismatch (expected %zu, got %zu)\n", 
                expected_len, result.length);
        FreeDumpArray(&result);
        unlink(file_a);
        unlink(file_b);
        unlink(file_out);
        return 0;
    }
    
    for (size_t i = 0; i < expected_len; i++) {
        if (!compare_statdata(&result.data[i], &expected[i])) {
            fprintf(stderr, "FAILED: data mismatch at index %zu\n", i);
            fprintf(stderr, "  Expected: id=%ld count=%d cost=%f primary=%u mode=%u\n",
                    expected[i].id, expected[i].count, expected[i].cost,
                    expected[i].primary, expected[i].mode);
            fprintf(stderr, "  Got:      id=%ld count=%d cost=%f primary=%u mode=%u\n",
                    result.data[i].id, result.data[i].count, result.data[i].cost,
                    result.data[i].primary, result.data[i].mode);
            FreeDumpArray(&result);
            unlink(file_a);
            unlink(file_b);
            unlink(file_out);
            return 0;
        }
    }
    
    FreeDumpArray(&result);
    unlink(file_a);
    unlink(file_b);
    unlink(file_out);
    
    printf("PASSED (%.3f ms)\n", elapsed_us / 1000.0);
    return 1;
}

int main() {
    printf("===StatData Test Suite ===\n\n");
    
    int passed = 0;
    int total = 0;
    long long total_time_us = 0;
    
    long long start = get_time_us();
    
    total++;
    if (run_test("case_1", 
                 case_1_in_a, 2,
                 case_1_in_b, 2,
                 case_1_out, 3)) {
        passed++;
    }
    
    total++;
    if (run_test("case_2",
                 case_2_in_a, 3,
                 case_2_in_b, 2,
                 case_2_out, 3)) {
        passed++;
    }
    
    total++;
    if (run_test("case_3",
                 case_3_in_a, 0,
                 case_3_in_b, 1,
                 case_3_out, 1)) {
        passed++;
    }
    
    long long end = get_time_us();
    total_time_us = end - start;
    
    printf("\n=== Test Results ===\n");
    printf("Passed: %d/%d\n", passed, total);
    printf("Total time: %.3f ms\n", total_time_us / 1000.0);
    
    if (passed == total) {
        printf("\nAll tests PASSED!\n");
        return 0;
    } else {
        printf("\nSome tests FAILED!\n");
        return 1;
    }
}
