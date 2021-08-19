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

  fprintf(stderr, "l2-norm\n");
  double l2_norm_old = baum_welch_single(fwd, bkw, observations, model, len);
  fprintf(stderr, " 0 : %f\n", l2_norm_old);
  for (int i = 1; i < 100; ++i) {
    double l2_norm_new = baum_welch_single(fwd, bkw, observations, model, len);
    fprintf(stderr, "%2d : %f\n", i, l2_norm_new);
    assert(l2_norm_new < l2_norm_old);
    l2_norm_old = l2_norm_new;
  }

  matrix_destroy(&fwd);
  matrix_destroy(&bkw);
  assert(fwd == NULL);
  assert(bkw == NULL);

  free(observations);
  model_destroy(&model);

  return 0;
}
