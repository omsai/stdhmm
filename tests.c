#include <limits.h>		/* SIZE_MAX */
#include <math.h>		/* log */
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
  double trans[] = { log(0.3), log(0.7),
		     log(0.2), log(0.8) };
  double emis[] = { log(0.6), log(0.4),
		    log(0.4), log(0.6) };
  double start[] = { log(0.4), log(0.6) };
  int ret = model_init(&model, trans, emis, start, 2, 2);
  ck_assert_ptr_nonnull(model);
  ck_assert_int_eq(ret, 0);
  free(model);
  model = NULL;

  /* Add errors to trans line */
  double orig = trans[1];
  trans[1] = log(0.1);
  ret = model_init(&model, trans, emis, start, 2, 2);
  ck_assert_ptr_null(model);
  ck_assert_int_eq(ret, 1);

  trans[1] = log(0.8);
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
  emis[2] = log(0.5);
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
  start[0] = log(0.5);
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
  double trans[] = { log(0.3), log(0.7),
		     log(0.2), log(0.8) };
  double emis[] = { log(0.6), log(0.4),
		    log(0.45), log(0.55) };
  double start[] = { log(0.35), log(0.65) };
  int ret = model_init(&model, trans, emis, start, 2, 2);
  ck_assert_ptr_nonnull(model);
  ck_assert_int_eq(ret, 0);

  ck_assert_int_eq(get_n_states(model), 2);

  ck_assert_double_eq(get_prob_trans(model, 0, 0), log(0.3));
  ck_assert_double_eq(get_prob_trans(model, 0, 1), log(0.7));
  ck_assert_double_eq(get_prob_trans(model, 1, 0), log(0.2));
  ck_assert_double_eq(get_prob_trans(model, 1, 1), log(0.8));

  ck_assert_double_eq(get_prob_emis(model, 0, 0), log(0.6));
  ck_assert_double_eq(get_prob_emis(model, 0, 1), log(0.4));
  ck_assert_double_eq(get_prob_emis(model, 1, 0), log(0.45));
  ck_assert_double_eq(get_prob_emis(model, 1, 1), log(0.55));

  ck_assert_double_eq(get_prob_start(model, 0), log(0.35));
  ck_assert_double_eq(get_prob_start(model, 1), log(0.65));

  free(model);
  model = NULL;
}
END_TEST

/* viterbi.h : viterbi */

START_TEST(viterbi_calculates_fever_model_hidden_states)
{
  enum { NORMAL, COLD, DIZZY, N_OBS };
  enum { HEALTHY, FEVER, N_STATES };
  const double trans[] = { log(0.7), log(0.3),
			   log(0.4), log(0.6) };
  const double emis[] = { log(0.5), log(0.4), log(0.1),
			  log(0.1), log(0.3), log(0.6) };
  const double start[] = { log(0.6), log(0.4) };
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

double get_trellis_log_prob(trellis_t* trellis, size_t i, model_n_t state);
void trellis_init(trellis_t** trellis, model_n_t n_states, size_t len);
void viterbi_fill_trellis(trellis_t* trellis, int* obs, model_t* hmm,
			  size_t len);
void trellis_destroy(trellis_t** trellis);

START_TEST(trellis_calculates_fever_model_probabilities)
{
  enum { NORMAL, COLD, DIZZY, N_OBS };
  enum { HEALTHY, FEVER, N_STATES };
  const double trans[] = { log(0.7), log(0.3),
			   log(0.4), log(0.6) };
  const double emis[] = { log(0.5), log(0.4), log(0.1),
			  log(0.1), log(0.3), log(0.6) };
  const double start[] = { log(0.6), log(0.4) };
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
  ck_assert_double_eq_tol(get_trellis_log_prob(trellis, 0, HEALTHY), -1.2039728, 1e-7);
  ck_assert_double_eq_tol(get_trellis_log_prob(trellis, 0, FEVER),   -3.2188758, 1e-7);
  ck_assert_double_eq_tol(get_trellis_log_prob(trellis, 1, HEALTHY), -2.4769385, 1e-7);
  ck_assert_double_eq_tol(get_trellis_log_prob(trellis, 1, FEVER),   -3.6119184, 1e-7);
  ck_assert_double_eq_tol(get_trellis_log_prob(trellis, 2, HEALTHY), -5.1361985, 1e-7);
  ck_assert_double_eq_tol(get_trellis_log_prob(trellis, 2, FEVER),   -4.1917369, 1e-7);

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
