/* Alphabetize, unless there's a compelling reason. */
#include <assert.h>		/* assert */
#include <math.h>		/* fabs, exp */
#include <stdio.h>		/* fprintf */
#include <stdlib.h>		/* malloc, free */

#include "training.h"
#include "matrix-internal.h"

int
main() {
  /* Coin-flip example from doi:10.1038/s41592-019-0702-6 */
  enum { HEADS, TAILS, N_OBS };
  enum { FAIR, BIASED, N_STATES };
  const double trans[] = { 0.6, 0.4,
			   0.4, 0.6 };
  const double emis[] = { 0.5, 0.5,
			  0.3, 0.7 };
  const double start[] = { 0.5, 0.5 };
  model_t* model = NULL;
  int ret = model_init(&model, trans, emis, start, NULL, N_STATES, N_OBS);
  assert(model != NULL);
  assert(ret == 0);

  size_t len = 5;
  int* observations = malloc(sizeof(int[len]));
  assert(observations != NULL);

  observations[0] = HEADS;
  observations[1] = HEADS;
  observations[2] = TAILS;
  observations[3] = TAILS;
  observations[4] = TAILS;
  matrix_t* fwd = NULL;
  matrix_t* bkw = NULL;
  matrix_init(&fwd, N_STATES, len);
  matrix_init(&bkw, N_STATES, len);
  assert(fwd != NULL);
  assert(bkw != NULL);
  baum_welch_single(fwd, bkw, observations, model, len);

  double expected_emis[2][2] =
    {
     /* HEADS, TAILS */
     {-0.669757, -0.717097},	/* FAIR */
     {-1.240728, -0.341327}	/* BIASED */
    };

  /* Assertions don't print actual values. */
  fprintf(stderr, "Emission states\n ob  st     actual   expected\n");
  for (size_t ob = HEADS; ob < N_OBS; ++ob)
    for (int state = FAIR; state < N_STATES; ++state)
      fprintf(stderr, "%2zu : %d -> %8.5f [%9.5f ]\n",
	      ob, state,
	      get_prob_emis(model, state, ob),
	      expected_emis[state][ob]);

  const double tol = 1e-5;
  for (size_t ob = HEADS; ob < N_OBS; ++ob)
    for (int state = FAIR; state < N_STATES; ++state)
      assert(fabs(get_prob_emis(model, state, ob) -
		  expected_emis[state][ob]) < tol);

  double expected_trans[2][2] =
    {
     /* FAIR, BIASED */
     {-0.446651, -1.021005},	/* FAIR */
     {-0.861765, -0.548901}	/* BIASED */
    };

  /* Assertions don't print actual values. */
  fprintf(stderr, "Transition states\n st  st     actual   expected\n");
  for (int from = FAIR; from < N_STATES; ++from)
    for (int to = FAIR; to < N_STATES; ++to)
      fprintf(stderr, "%2d : %d -> %8.5f [%9.5f ]\n",
	      from, to,
	      get_prob_trans(model, from, to),
	      expected_trans[from][to]);

  for (int from = FAIR; from < N_STATES; ++from)
    for (int to = FAIR; to < N_STATES; ++to)
      assert(fabs(get_prob_trans(model, from, to) -
		  expected_trans[from][to]) < tol);

  matrix_destroy(&fwd);
  matrix_destroy(&bkw);
  assert(fwd == NULL);
  assert(bkw == NULL);

  free(observations);
  model_destroy(&model);

  return 0;
}
