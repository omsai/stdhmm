/* Alphabetize, unless there's a compelling reason. */
#include <assert.h>		/* assert */
#include <math.h>		/* fabs */
#include <stdio.h>		/* fprintf */
#include <stdlib.h>		/* malloc, free */

#include "model.h"		/* model_t */
#include "helper-trellis.h"
#include "training.h"		/* forward */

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
  int ret = model_init(&model, trans, emis, start, N_STATES, N_OBS);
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
  trellis_t* trellis = NULL;
  trellis_init(&trellis, get_n_states(model), len);
  assert(trellis != NULL);
  forward_fill_trellis(trellis, observations, model, len);

  double expected[5][2] =
    {
     /* FAIR, BIASED */
     {-1.38629, -1.89712},
     {-2.25379, -2.86470},
     {-3.14888, -2.93107},
     {-3.74914, -3.36927},
     {-4.27268, -3.86110}
    };

  /* Assertions don't print actual values. */
  fprintf(stderr, "Trellis states\n i  obs     actual   expected\n");
  for (size_t i = 0; i < len; ++i)
    for (int state = FAIR; state < N_STATES; ++state)
      fprintf(stderr, "%2zu : %d -> %8.5f [%9.5f ]\n",
	      i, observations[i],
	      trlp(trellis, i, state),
	      expected[i][state]);
  
  const double tol = 1e-5;
  for (size_t i = 0; i < len; ++i)
    for (int state = FAIR; state < N_STATES; ++state)
      assert(fabs(trlp(trellis, i, state) - expected[i][state]) < tol);

  trellis_destroy(&trellis);
  assert(trellis == NULL);

  free(observations);
  model_destroy(&model);

  return 0;
}
