#include "../brick_game/tetris/backend.h"
#include "suites.h"

int main(void) {
    Suite *suites[] = {tetrisTests()};

    SRunner *runner = srunner_create(suites[0]);

    for (size_t i = 1; i < sizeof(suites) / sizeof(Suite *); i++) {
        srunner_add_suite(runner, suites[i]);
    }

    srunner_run_all(runner, CK_NORMAL);
    int failed_count = srunner_ntests_failed(runner);
    srunner_free(runner);

    return failed_count ? EXIT_FAILURE : EXIT_SUCCESS;
}