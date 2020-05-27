#include <math.h>		/* log */
#include <stdlib.h>		/* malloc, free */

#include <check.h>

#include "model.h"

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

Suite* suite_model()
{
  Suite* suite;
  suite = suite_create("model");

  TCase* test_case;
  test_case = tcase_create("core");
  tcase_add_test(test_case, model_init_validates_all_probs);
  tcase_add_test(test_case, model_accessors);
  suite_add_tcase(suite, test_case);

  return suite;
}
