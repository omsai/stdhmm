/* Alphabetize, unless there's a compelling reason. */
#include <assert.h>		/* assert */
#include <math.h>		/* fabs, exp */
#include <stdio.h>		/* fprintf */
#include <stdlib.h>		/* malloc, free */

#include "fwd_bkw-internal.h"
#include "matrix-internal.h"
#include "random.h"
#include "simulation.h"
#include "training.h"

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

  const double trans_actual[] = { 0.8, 0.2,
				  0.2, 0.8 };
  const double emis_actual[] = { 0.5, 0.5,
				 0.1, 0.9 };
  model_t* model_actual = NULL;
  ret = model_init(&model_actual, trans_actual, emis_actual, start, NULL,
		   N_STATES, N_OBS);
  assert(model_actual != NULL);
  assert(ret == 0);

  /* Arguments to simulate. */
  prng_t* gen = NULL;
  random_init(&gen, 123);
  assert(gen != NULL);
  size_t len = 1000;
  int* obs = malloc(sizeof(int[len]));
  int* states = malloc(sizeof(int[len]));

  /* Arguments to Baum-Welch algorithm. */
  matrix_t* fwd = NULL;
  matrix_t* bkw = NULL;
  matrix_init(&fwd, N_STATES, len);
  matrix_init(&bkw, N_STATES, len);
  assert(fwd != NULL);
  assert(bkw != NULL);

  for (size_t i = 0; i < 500; ++i) {
    simulate(obs, states, model_actual, len, gen);
    baum_welch_single(fwd, bkw, obs, model, len);
  }

  /* Assertions don't print actual values. */
  fprintf(stderr, "Emission states\n ob  st     actual   expected\n");
  for (size_t ob = HEADS; ob < N_OBS; ++ob)
    for (int state = FAIR; state < N_STATES; ++state)
      fprintf(stderr, "%2zu : %d -> %8.5f [%9.5f ]\n",
	      ob, state,
	      get_prob_emis(model, state, ob),
	      get_prob_emis(model_actual, state, ob));

  const double tol = 1e-1;
  for (size_t ob = HEADS; ob < N_OBS; ++ob)
    for (int state = FAIR; state < N_STATES; ++state)
      assert(fabs(get_prob_emis(model, state, ob) -
		  get_prob_emis(model_actual, state, ob)) < tol);

  /* Assertions don't print actual values. */
  fprintf(stderr, "Transition states\n st  st     actual   expected\n");
  for (int from = FAIR; from < N_STATES; ++from)
    for (int to = FAIR; to < N_STATES; ++to)
      fprintf(stderr, "%2d : %d -> %8.5f [%9.5f ]\n",
	      from, to,
	      get_prob_trans(model, from, to),
	      get_prob_trans(model_actual, from, to));

  for (int from = FAIR; from < N_STATES; ++from)
    for (int to = FAIR; to < N_STATES; ++to)
      assert(fabs(get_prob_trans(model, from, to) -
		  get_prob_trans(model_actual, from, to)) < tol);

  matrix_destroy(&fwd);
  matrix_destroy(&bkw);
  assert(fwd == NULL);
  assert(bkw == NULL);

  free(obs);
  free(states);
  random_destroy(&gen);
  assert(gen == NULL);

  model_destroy(&model);
  model_destroy(&model_actual);
  assert(model == NULL);
  assert(model_actual == NULL);

  return 0;
}
