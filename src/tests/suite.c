#include "suites.h"

// START_TEST(get_score) {
//     int score = getHighScore("high_score/HS");
//     int originalScore = 0;

//     FILE *f = fopen("high_score/HS", "r");
//     fscanf(f, "%d", &originalScore);
//     fclose(f);

//     ck_assert_int_eq(score, originalScore);
// }
// END_TEST

// START_TEST(piece_initialisation) {
//     int size = 4;

//     int **piece = piece_init();

//     for (int i = 0; i < size; i++) {
//         for (int k = 0; k < size; k++) {
//             ck_assert_int_eq(piece[i][k], 0);
//         }
//     }

//     for (int i = 0; i < size; i++) {
//         free(piece[i]);
//     }
//     free(piece);
// }
// END_TEST

// START_TEST(copy_piece) {
//     int size = 4;

//     int **src = piece_init();
//     int **dest = piece_init();

//     for (int k = 0; k < size; k++) {
//         src[0][k] = 1;
//     }

//     copyPiece(dest, src);

//     for (int i = 0; i < size; i++) {
//         ck_assert_int_eq(dest[0][i], src[0][i]);
//     }

//     for (int i = 0; i < size; i++) {
//         free(dest[i]);
//         free(src[i]);
//     }
//     free(dest);
//     free(src);
// }
// END_TEST

START_TEST(random) {
    int size = 4;
    int randNum = getRandomNum();
    int **src = piece_init();

    copyRandomPiece(src, pieces[randNum]);

    for (int i = 0; i < size; i++) {
        for (int k = 0; k < size; k++) {
            ck_assert_int_eq(src[i][k], pieces[randNum][i][k]);
        }
    }

    for (int i = 0; i < size; i++) {
        free(src[i]);
    }
    free(src);
}
END_TEST

Suite *tetrisTests(void) {
    Suite *suite = suite_create("tetrisTests");
    TCase *tcase_core = tcase_create("Core of tetrisTests");

    tcase_add_test(tcase_core, random);
    // tcase_add_test(tcase_core, s21_sum_matrix_2);
    // tcase_add_test(tcase_core, s21_sum_matrix_3);
    // tcase_add_test(tcase_core, s21_sum_matrix_4);
    // tcase_add_test(tcase_core, s21_sum_matrix_5);
    // tcase_add_test(tcase_core, s21_sum_matrix_6);

    suite_add_tcase(suite, tcase_core);

    return suite;
}
