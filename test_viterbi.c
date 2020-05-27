#include <stdlib.h>		/* malloc, free */

#include <check.h>

#include "ptr.h"
#include "viterbi.h"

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
  check_ptr(observations, "observations");
  int* hidden_states = malloc(sizeof(int[len]));
  check_ptr(hidden_states, "hidden_states");

  observations[0] = NORMAL;
  observations[1] = COLD;
  observations[2] = DIZZY;
  viterbi(hidden_states, observations, model, len);

  free(model);
  model = NULL;
}
END_TEST

Suite* suite_viterbi()
{
  Suite* suite;
  suite = suite_create("viterbi");

  TCase* test_case;
  test_case = tcase_create("trellis");
  tcase_add_test(test_case, trellis_calculates_fever_model_probabilities);
  suite_add_tcase(suite, test_case);
  
  return suite;
}
