#include <limits.h>		/* SIZE_MAX */
#include <math.h>		/* log1p */
#ifdef DEBUG
#include <stdio.h>		/* printf */
#endif  /* DEBUG */
#include <stdlib.h>		/* malloc, free, EXIT_SUCCESS, EXIT_FAILURE */

#include <check.h>

#include "model.h"
#include "ptr.h"
#include "viterbi.h"

/* ptr.h : check_ptr */

START_TEST(check_ptr_allows_tiny_malloc)
{
  char* tiny = malloc(sizeof(char));
  check_ptr(tiny, "tiny");
  ck_assert_ptr_nonnull(tiny);
  free(tiny);
}
END_TEST

START_TEST(check_ptr_exits_too_big_malloc)
{
  char* too_big = malloc(SIZE_MAX /2);
  check_ptr(too_big, "too_big");
}
END_TEST

/* model.h : model_init */

START_TEST(model_init_validates_all_probs)
{
  model_t* model = NULL;
  /* Rain-Dry, Low-High atmospheric pressure Markov model:
     https://cse.buffalo.edu/~jcorso/t/CSE555/files/lecture_hmm.pdf */
  double trans[] = { log1p(0.3), log1p(0.7),
		     log1p(0.2), log1p(0.8) };
  double emis[] = { log1p(0.6), log1p(0.4),
		    log1p(0.4), log1p(0.6) };
  double start[] = { log1p(0.4), log1p(0.6) };
  int ret = model_init(&model, trans, emis, start, 2, 2);
  ck_assert_ptr_nonnull(model);
  ck_assert_int_eq(ret, 0);
  free(model);
  model = NULL;

  /* Add errors to trans line */
  double orig = trans[1];
  trans[1] = log1p(0.1);
  ret = model_init(&model, trans, emis, start, 2, 2);
  ck_assert_ptr_null(model);
  ck_assert_int_eq(ret, 1);

  trans[1] = log1p(0.8);
  ret = model_init(&model, trans, emis, start, 2, 2);
  ck_assert_ptr_null(model);
  ck_assert_int_eq(ret, 1);
  trans[1] = orig;

  ret = model_init(&model, trans, emis, start, 2, 2);
  ck_assert_ptr_nonnull(model);
  ck_assert_int_eq(ret, 0);
  free(model);
  model = NULL;

  /* Add errors to emis line */
  orig = emis[2];
  emis[2] = log1p(0.5);
  ret = model_init(&model, trans, emis, start, 2, 2);
  ck_assert_ptr_null(model);
  ck_assert_int_eq(ret, 1);
  emis[2] = orig;

  ret = model_init(&model, trans, emis, start, 2, 2);
  ck_assert_ptr_nonnull(model);
  ck_assert_int_eq(ret, 0);
  free(model);
  model = NULL;

  /* Add errors to start line */
  orig = start[0];
  start[0] = log1p(0.5);
  ret = model_init(&model, trans, emis, start, 2, 2);
  ck_assert_ptr_null(model);
  ck_assert_int_eq(ret, 1);
  start[0] = orig;

  ret = model_init(&model, trans, emis, start, 2, 2);
  ck_assert_ptr_nonnull(model);
  ck_assert_int_eq(ret, 0);
  free(model);
  model = NULL;
}
END_TEST

/* model.h : get_n_states get_prob_trans get_prob_emis get_prob_start */

START_TEST(model_accessors)
{
  model_t* model = NULL;
  /* Rain-Dry, Low-High atmospheric pressure Markov model:
     https://cse.buffalo.edu/~jcorso/t/CSE555/files/lecture_hmm.pdf */
  double trans[] = { log1p(0.3), log1p(0.7),
		     log1p(0.2), log1p(0.8) };
  double emis[] = { log1p(0.6), log1p(0.4),
		    log1p(0.45), log1p(0.55) };
  double start[] = { log1p(0.35), log1p(0.65) };
  int ret = model_init(&model, trans, emis, start, 2, 2);
  ck_assert_ptr_nonnull(model);
  ck_assert_int_eq(ret, 0);

  ck_assert_int_eq(get_n_states(model), 2);

  ck_assert_double_eq(get_prob_trans(model, 0, 0), log1p(0.3));
  ck_assert_double_eq(get_prob_trans(model, 0, 1), log1p(0.7));
  ck_assert_double_eq(get_prob_trans(model, 1, 0), log1p(0.2));
  ck_assert_double_eq(get_prob_trans(model, 1, 1), log1p(0.8));

  ck_assert_double_eq(get_prob_emis(model, 0, 0), log1p(0.6));
  ck_assert_double_eq(get_prob_emis(model, 0, 1), log1p(0.4));
  ck_assert_double_eq(get_prob_emis(model, 1, 0), log1p(0.45));
  ck_assert_double_eq(get_prob_emis(model, 1, 1), log1p(0.55));

  ck_assert_double_eq(get_prob_start(model, 0), log1p(0.35));
  ck_assert_double_eq(get_prob_start(model, 1), log1p(0.65));

  free(model);
  model = NULL;
}
END_TEST

/* viterbi.h : viterbi */

START_TEST(viterbi_calculates_fever_model_hidden_states)
{
  enum { NORMAL, COLD, DIZZY, N_OBS };
  enum { HEALTHY, FEVER, N_STATES };
  const double trans[] = { log1p(0.7), log1p(0.3),
			   log1p(0.4), log1p(0.6) };
  const double emis[] = { log1p(0.5), log1p(0.4), log1p(0.1),
			  log1p(0.1), log1p(0.3), log1p(0.6) };
  const double start[] = { log1p(0.6), log1p(0.4) };
  model_t* model = NULL;
  int ret = model_init(&model, trans, emis, start, N_STATES, N_OBS);
  ck_assert_ptr_nonnull(model);
  ck_assert_int_eq(ret, 0);

  size_t len = 3;
  int* observations = malloc(sizeof(int[len]));
  ck_assert_ptr_nonnull(observations);
  int* hidden_states = malloc(sizeof(int[len]));
  ck_assert_ptr_nonnull(hidden_states);

  observations[0] = NORMAL;
  observations[1] = COLD;
  observations[2] = DIZZY;
  viterbi(hidden_states, observations, model, len);

  ck_assert_int_eq(hidden_states[0], HEALTHY);
  ck_assert_int_eq(hidden_states[1], HEALTHY);
  ck_assert_int_eq(hidden_states[2], FEVER);

  free(observations);
  free(hidden_states);
  free(model);
  observations = NULL;
  hidden_states = NULL;
  model = NULL;
}
END_TEST

/* viterbi.c : internal API */

double trlp(trellis_t* trellis, size_t i, model_n_t state);
void trellis_init(trellis_t** trellis, model_n_t n_states, size_t len);
void viterbi_fill_trellis(trellis_t* trellis, int* obs, model_t* hmm,
			  size_t len);
void trellis_destroy(trellis_t** trellis);

START_TEST(trellis_calculates_fever_model_probabilities)
{
  enum { NORMAL, COLD, DIZZY, N_OBS };
  enum { HEALTHY, FEVER, N_STATES };
  const double trans[] = { log1p(0.7), log1p(0.3),
			   log1p(0.4), log1p(0.6) };
  const double emis[] = { log1p(0.5), log1p(0.4), log1p(0.1),
			  log1p(0.1), log1p(0.3), log1p(0.6) };
  const double start[] = { log1p(0.6), log1p(0.4) };
  model_t* model = NULL;
  int ret = model_init(&model, trans, emis, start, N_STATES, N_OBS);
  ck_assert_ptr_nonnull(model);
  ck_assert_int_eq(ret, 0);

  size_t len = 3;
  int* observations = malloc(sizeof(int[len]));
  ck_assert_ptr_nonnull(observations);
  int* hidden_states = malloc(sizeof(int[len]));
  ck_assert_ptr_nonnull(hidden_states);

  observations[0] = NORMAL;
  observations[1] = COLD;
  observations[2] = DIZZY;

  trellis_t* trellis = NULL;
  trellis_init(&trellis, get_n_states(model), len);
  ck_assert_ptr_nonnull(trellis);

  viterbi_fill_trellis(trellis, observations, model, len);
  ck_assert_double_eq_tol(trlp(trellis, 0, HEALTHY), 1.40000, 1e-7);
  ck_assert_double_eq_tol(trlp(trellis, 0, FEVER),   0.54000, 1e-7);
  ck_assert_double_eq_tol(trlp(trellis, 1, HEALTHY), 4.71200, 1e-7);
  ck_assert_double_eq_tol(trlp(trellis, 1, FEVER),   3.05600, 1e-7);
  ck_assert_double_eq_tol(trlp(trellis, 2, HEALTHY), 9.68144, 1e-7);
  ck_assert_double_eq_tol(trlp(trellis, 2, FEVER),  10.88096, 1e-7);

  trellis_destroy(&trellis);
  ck_assert_ptr_null(trellis);

  free(observations);
  free(hidden_states);
  free(model);
  observations = NULL;
  hidden_states = NULL;
  model = NULL;
}
END_TEST

START_TEST(viterbi_calculates_tss_model_hidden_states)
{
  /* See https://gitlab.com/coregenomics/evolength/-/blob/master/R/models.R */
  enum { NO_SIGNAL, ENRICHED, DEPLETED, N_OBS };
  enum { B, N1, N2, N3, P1, P2, P3, N_STATES };

  /* Sparse transition matrix:

            B    N1  N2  N3    P1  P2   P3
      B  0.99 0.005 0.0 0.0 0.005 0.0 0.00
      N1 0.00 0.000 1.0 0.0 0.000 0.0 0.00
      N2 0.00 0.000 0.5 0.5 0.000 0.0 0.00
      N3 1.00 0.000 0.0 0.0 0.000 0.0 0.00
      P1 0.00 0.000 0.0 0.0 0.500 0.5 0.00
      P2 0.00 0.000 0.0 0.0 0.450 0.1 0.45
      P3 0.50 0.000 0.0 0.0 0.000 0.0 0.50
  */
  double trans[N_STATES * N_STATES];
  for (int i = 0; i < N_STATES * N_STATES; ++i)
    trans[i] = log1p(0.0);
  /* Background to TSS transitions. */
  trans[B  * N_STATES + B ] = log1p(0.990);
  trans[B  * N_STATES + N1] = log1p(0.005);
  trans[B  * N_STATES + P1] = log1p(0.005);
  /* Non-peaked TSS transitions. */
  trans[N1 * N_STATES + N2] = log1p(1.0);
  trans[N2 * N_STATES + N2] = log1p(0.5);
  trans[N2 * N_STATES + N3] = log1p(0.5);
  trans[N3 * N_STATES + B ] = log1p(1.0);
  /* Peaked TSS transitions. */
  trans[P1 * N_STATES + P1] = log1p(0.5);
  trans[P1 * N_STATES + P2] = log1p(0.5);
  trans[P2 * N_STATES + P1] = log1p(0.45);
  trans[P2 * N_STATES + P2] = log1p(0.10);
  trans[P2 * N_STATES + P3] = log1p(0.45);
  trans[P3 * N_STATES + P3] = log1p(0.5);
  trans[P3 * N_STATES + B ] = log1p(0.5);

#ifdef DEBUG
  /* See what the implementation-specific log1p(0.0) does! */
  for (int i = 0; i < N_STATES; ++i) {
    for (int j = 0; j < N_STATES; ++j) {
      double value = expm1(trans[i * N_STATES + j]);
      value != 0.0 ? printf("%.3f ", value) : printf("      ");
    }
    printf("\n");
  }
#endif  /* DEBUG */

  /* Dense emission matrix. */
  double emis[N_STATES * N_OBS] =
    {/* NO_SIGNAL, ENRICHED, DEPLETED */
     log1p(0.90), log1p(0.05), log1p(0.05), /* B  */
     log1p(0.09), log1p(0.90), log1p(0.01), /* N1 */
     log1p(0.09), log1p(0.90), log1p(0.01), /* N2 */
     log1p(0.09), log1p(0.90), log1p(0.01), /* N3 */
     log1p(0.10), log1p(0.45), log1p(0.45), /* P1 */
     log1p(0.10), log1p(0.45), log1p(0.45), /* P2 */
     log1p(0.10), log1p(0.45), log1p(0.45)  /* P3 */
    };

  /* Sparse start values. */
  double start[N_STATES];
  for (int i = 0; i < N_STATES; ++i)
    start[i] = log1p(0.0);
  start[B] = log1p(1.00);

  model_t* model = NULL;
  int ret = model_init(&model, trans, emis, start, N_STATES, N_OBS);
  ck_assert_ptr_nonnull(model);
  ck_assert_int_eq(ret, 0);

  size_t len = 92;
  int* observations = malloc(sizeof(int[len]));
  ck_assert_ptr_nonnull(observations);

  /* These observations are from ENCODE enhancer ID EH37E0477524 + strand.  See
     section 2.2.5 of https://coregenomics.gitlab.io/evolength/ generated by
     git commit 24df359 of https://gitlab.com/coregenomics/evolength */
  size_t depleteds[] = { 19, 22, 26, 27, 28, 29, 30, 31, 36, 54, 55, 56,
			 57, 58, 59, 61, 63, 71, 78, 79, 80, 81, 82, 84 };
  size_t is_depleted = depleteds[0];
  size_t j = 0;
  for (size_t i = 0; i < len; ++i) {
    if (i != is_depleted)
      observations[i] = NO_SIGNAL;
    else {
      is_depleted = depleteds[++j];
      observations[i] = DEPLETED;
    }
  }

  int* hidden_states = malloc(sizeof(int[len]));
  ck_assert_ptr_nonnull(hidden_states);
  viterbi(hidden_states, observations, model, len);

  /* These hidden states were calculated from the RcppHMM mentioned in the
     observations URLs and git commit ID above. */
  int expected_states[] =
    { B, B, B, B, B, B, B, B, B, B,
      B, B, B, B, B, B, B, B, B, B,
      B, B, B, B, B, B, P1, P1, P1, P1,
      P2, P3, B, B, B, B, B, B, B, B,
      B, B, B, B, B, B, B, B, B, B,
      B, B, B, B, P1, P1, P1, P1, P2, P3,
      B, B, B, B, B, B, B, B, B, B,
      B, B, B, B, B, B, B, B, P1, P1,
      P1, P2, P3, B, B, B, B, B, B, B,
      B, B, B };

#ifdef DEBUG
  for (size_t i = 0; i < len; ++i)
    printf("%2zu : %d -> %d [%d]\n",
  	   i, observations[i], hidden_states[i], expected_states[i]);
#endif  /* DEBUG */

  ck_assert_int_eq(hidden_states[0], expected_states[0]);
  ck_assert_int_eq(hidden_states[1], expected_states[1]);
  ck_assert_int_eq(hidden_states[2], expected_states[2]);
  ck_assert_int_eq(hidden_states[3], expected_states[3]);
  ck_assert_int_eq(hidden_states[4], expected_states[4]);
  ck_assert_int_eq(hidden_states[5], expected_states[5]);
  ck_assert_int_eq(hidden_states[6], expected_states[6]);
  ck_assert_int_eq(hidden_states[7], expected_states[7]);
  ck_assert_int_eq(hidden_states[8], expected_states[8]);
  ck_assert_int_eq(hidden_states[9], expected_states[9]);
  ck_assert_int_eq(hidden_states[10], expected_states[10]);
  ck_assert_int_eq(hidden_states[11], expected_states[11]);
  ck_assert_int_eq(hidden_states[12], expected_states[12]);
  ck_assert_int_eq(hidden_states[13], expected_states[13]);
  ck_assert_int_eq(hidden_states[14], expected_states[14]);
  ck_assert_int_eq(hidden_states[15], expected_states[15]);
  ck_assert_int_eq(hidden_states[16], expected_states[16]);
  ck_assert_int_eq(hidden_states[17], expected_states[17]);
  ck_assert_int_eq(hidden_states[18], expected_states[18]);
  ck_assert_int_eq(hidden_states[19], expected_states[19]);
  ck_assert_int_eq(hidden_states[20], expected_states[20]);
  ck_assert_int_eq(hidden_states[21], expected_states[21]);
  ck_assert_int_eq(hidden_states[22], expected_states[22]);
  ck_assert_int_eq(hidden_states[23], expected_states[23]);
  ck_assert_int_eq(hidden_states[24], expected_states[24]);
  ck_assert_int_eq(hidden_states[25], expected_states[25]);
  ck_assert_int_eq(hidden_states[26], expected_states[26]);
  ck_assert_int_eq(hidden_states[27], expected_states[27]);
  ck_assert_int_eq(hidden_states[28], expected_states[28]);
  ck_assert_int_eq(hidden_states[29], expected_states[29]);
  ck_assert_int_eq(hidden_states[30], expected_states[30]);
  ck_assert_int_eq(hidden_states[31], expected_states[31]);
  ck_assert_int_eq(hidden_states[32], expected_states[32]);
  ck_assert_int_eq(hidden_states[33], expected_states[33]);
  ck_assert_int_eq(hidden_states[34], expected_states[34]);
  ck_assert_int_eq(hidden_states[35], expected_states[35]);
  ck_assert_int_eq(hidden_states[36], expected_states[36]);
  ck_assert_int_eq(hidden_states[37], expected_states[37]);
  ck_assert_int_eq(hidden_states[38], expected_states[38]);
  ck_assert_int_eq(hidden_states[39], expected_states[39]);
  ck_assert_int_eq(hidden_states[40], expected_states[40]);
  ck_assert_int_eq(hidden_states[41], expected_states[41]);
  ck_assert_int_eq(hidden_states[42], expected_states[42]);
  ck_assert_int_eq(hidden_states[43], expected_states[43]);
  ck_assert_int_eq(hidden_states[44], expected_states[44]);
  ck_assert_int_eq(hidden_states[45], expected_states[45]);
  ck_assert_int_eq(hidden_states[46], expected_states[46]);
  ck_assert_int_eq(hidden_states[47], expected_states[47]);
  ck_assert_int_eq(hidden_states[48], expected_states[48]);
  ck_assert_int_eq(hidden_states[49], expected_states[49]);
  ck_assert_int_eq(hidden_states[50], expected_states[50]);
  ck_assert_int_eq(hidden_states[51], expected_states[51]);
  ck_assert_int_eq(hidden_states[52], expected_states[52]);
  ck_assert_int_eq(hidden_states[53], expected_states[53]);
  ck_assert_int_eq(hidden_states[54], expected_states[54]);
  ck_assert_int_eq(hidden_states[55], expected_states[55]);
  ck_assert_int_eq(hidden_states[56], expected_states[56]);
  ck_assert_int_eq(hidden_states[57], expected_states[57]);
  ck_assert_int_eq(hidden_states[58], expected_states[58]);
  ck_assert_int_eq(hidden_states[59], expected_states[59]);
  ck_assert_int_eq(hidden_states[60], expected_states[60]);
  ck_assert_int_eq(hidden_states[61], expected_states[61]);
  ck_assert_int_eq(hidden_states[62], expected_states[62]);
  ck_assert_int_eq(hidden_states[63], expected_states[63]);
  ck_assert_int_eq(hidden_states[64], expected_states[64]);
  ck_assert_int_eq(hidden_states[65], expected_states[65]);
  ck_assert_int_eq(hidden_states[66], expected_states[66]);
  ck_assert_int_eq(hidden_states[67], expected_states[67]);
  ck_assert_int_eq(hidden_states[68], expected_states[68]);
  ck_assert_int_eq(hidden_states[69], expected_states[69]);
  ck_assert_int_eq(hidden_states[70], expected_states[70]);
  ck_assert_int_eq(hidden_states[71], expected_states[71]);
  ck_assert_int_eq(hidden_states[72], expected_states[72]);
  ck_assert_int_eq(hidden_states[73], expected_states[73]);
  ck_assert_int_eq(hidden_states[74], expected_states[74]);
  ck_assert_int_eq(hidden_states[75], expected_states[75]);
  ck_assert_int_eq(hidden_states[76], expected_states[76]);
  ck_assert_int_eq(hidden_states[77], expected_states[77]);
  ck_assert_int_eq(hidden_states[78], expected_states[78]);
  ck_assert_int_eq(hidden_states[79], expected_states[79]);
  ck_assert_int_eq(hidden_states[80], expected_states[80]);
  ck_assert_int_eq(hidden_states[81], expected_states[81]);
  ck_assert_int_eq(hidden_states[82], expected_states[82]);
  ck_assert_int_eq(hidden_states[83], expected_states[83]);
  ck_assert_int_eq(hidden_states[84], expected_states[84]);
  ck_assert_int_eq(hidden_states[85], expected_states[85]);
  ck_assert_int_eq(hidden_states[86], expected_states[86]);
  ck_assert_int_eq(hidden_states[87], expected_states[87]);
  ck_assert_int_eq(hidden_states[88], expected_states[88]);
  ck_assert_int_eq(hidden_states[89], expected_states[89]);
  ck_assert_int_eq(hidden_states[90], expected_states[90]);
  ck_assert_int_eq(hidden_states[91], expected_states[91]);

  free(observations);
  free(hidden_states);
  free(model);
  observations = NULL;
  hidden_states = NULL;
  model = NULL;
}
END_TEST

int main()
{
  /* This empty suite adds a newline to read test output more easily. */
  Suite* suite_empty = suite_create("");

  Suite* suite_ptr = suite_create("ptr");
  TCase* case_limits = tcase_create("limits");
  tcase_add_test(case_limits, check_ptr_allows_tiny_malloc);
  tcase_add_exit_test(case_limits, check_ptr_exits_too_big_malloc,
		      EXIT_FAILURE);
  suite_add_tcase(suite_ptr, case_limits);

  Suite* suite_model = suite_create("model");
  TCase* case_init = tcase_create("init");
  tcase_add_test(case_init, model_init_validates_all_probs);
  suite_add_tcase(suite_model, case_init);
  TCase* case_accessors = tcase_create("init");
  tcase_add_test(case_accessors, model_accessors);
  suite_add_tcase(suite_model, case_accessors);

  Suite* suite_viterbi = suite_create("viterbi");
  TCase* case_viterbi = tcase_create("viterbi");
  tcase_add_test(case_viterbi, viterbi_calculates_fever_model_hidden_states);
  tcase_add_test(case_viterbi, viterbi_calculates_tss_model_hidden_states);
  suite_add_tcase(suite_viterbi, case_viterbi);
  TCase* case_trellis = tcase_create("trellis");
  tcase_add_test(case_trellis, trellis_calculates_fever_model_probabilities);
  suite_add_tcase(suite_viterbi, case_trellis);

  SRunner* runner = srunner_create(suite_empty);
  srunner_add_suite(runner, suite_ptr);
  srunner_add_suite(runner, suite_model);
  srunner_add_suite(runner, suite_viterbi);

  srunner_run_all(runner, CK_NORMAL);
  int n_failed = srunner_ntests_failed(runner);
  srunner_free(runner);

  return n_failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
