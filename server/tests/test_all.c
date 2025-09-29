#include <stdio.h>
#include <stdlib.h>

int run_test(const char* cmd, const char* name) {
    printf("[Test Harness] Running %s...\n", name);
    int result = system(cmd);
    if (result == 0) {
        printf("[Test Harness] %s PASSED\n", name);
    } else {
        printf("[Test Harness] %s FAILED (code %d)\n", name, result);
    }
    return result;
}

int main() {
    int failed = 0;
    failed += run_test("./test_player", "Player Module");
    failed += run_test("./test_ai", "AI Module");
    failed += run_test("./test_minion", "Minion Module");
    failed += run_test("./test_turret", "Turret Module");
    failed += run_test("./test_vision", "Vision Module");
    if (failed == 0) {
        printf("\n[ALL TESTS PASSED]\n");
        return 0;
    } else {
        printf("\n[SOME TESTS FAILED]\n");
        return 1;
    }
} 