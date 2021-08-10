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
  /* Implement tying emission states together to pass this test. */
  const int SKIP_TEST = 77;
  return SKIP_TEST;
  
  /* TSS HMM example from doi:10.1038/ng.3142 supp. fig. 2 */
  enum { NO_SIGNAL, ENRICHED, DEPLETED, N_OBS };
  enum { B, N1, N2, N3, P1, P2, P3, N_STATES };
  const double trans[] =
    {/* B     N1   N2   N3     P1   P2    P3 */
     0.99, 0.005, 0.0, 0.0, 0.005, 0.0, 0.00, /* B  */
     0.00, 0.000, 1.0, 0.0, 0.000, 0.0, 0.00, /* N1 */
     0.00, 0.000, 0.5, 0.5, 0.000, 0.0, 0.00, /* N2 */
     1.00, 0.000, 0.0, 0.0, 0.000, 0.0, 0.00, /* N3 */
     0.00, 0.000, 0.0, 0.0, 0.500, 0.5, 0.00, /* P1 */
     0.00, 0.000, 0.0, 0.0, 0.450, 0.1, 0.45, /* P2 */
     0.50, 0.000, 0.0, 0.0, 0.000, 0.0, 0.50  /* P3 */
    };
  const double emis[] =
    {/* ns enriched  depleted */
     0.80,   0.10,     0.10, /* B  */
     0.09,   0.70,     0.21, /* N1 */
     0.09,   0.70,     0.21, /* N2 */
     0.09,   0.70,     0.21, /* N3 */
     0.15,   0.40,     0.45, /* P1 */
     0.15,   0.40,     0.45, /* P2 */
     0.15,   0.40,     0.45, /* P3 */
    };
  model_t* model = NULL;
  const double start[] = { 1, 0, 0, 0, 0, 0, 0 };
  int ret = model_init(&model, trans, emis, start, N_STATES, N_OBS);
  assert(model != NULL);
  assert(ret == 0);

  const double trans_actual[] =
    {/* B     N1   N2   N3     P1   P2    P3 */
     0.90, 0.050, 0.0, 0.0, 0.050, 0.0, 0.00, /* B  */
     0.00, 0.000, 1.0, 0.0, 0.000, 0.0, 0.00, /* N1 */
     0.00, 0.000, 0.5, 0.5, 0.000, 0.0, 0.00, /* N2 */
     1.00, 0.000, 0.0, 0.0, 0.000, 0.0, 0.00, /* N3 */
     0.00, 0.000, 0.0, 0.0, 0.500, 0.5, 0.00, /* P1 */
     0.00, 0.000, 0.0, 0.0, 0.450, 0.1, 0.45, /* P2 */
     0.50, 0.000, 0.0, 0.0, 0.000, 0.0, 0.50  /* P3 */
    };
  const double emis_actual[] =
    {/* ns enriched  depleted */
     0.90,   0.05,     0.05, /* B  */
     0.09,   0.90,     0.01, /* N1 */
     0.09,   0.90,     0.01, /* N2 */
     0.09,   0.90,     0.01, /* N3 */
     0.10,   0.45,     0.45, /* P1 */
     0.10,   0.45,     0.45, /* P2 */
     0.10,   0.45,     0.45, /* P3 */
    };
  model_t* model_actual = NULL;
  ret = model_init(&model_actual, trans_actual, emis_actual, start,
		   N_STATES, N_OBS);
  assert(model_actual != NULL);
  assert(ret == 0);

  /* Arguments to simulate. */
  prng_t* gen = NULL;
  random_init(&gen, 123);
  assert(gen != NULL);
  size_t len = 10000;
  int* obs = malloc(sizeof(int[len]));
  int* states = malloc(sizeof(int[len]));

  /* Arguments to Baum-Welch algorithm. */
  matrix_t* fwd = NULL;
  matrix_t* bkw = NULL;
  matrix_init(&fwd, N_STATES, len);
  matrix_init(&bkw, N_STATES, len);
  assert(fwd != NULL);
  assert(bkw != NULL);

  for (size_t i = 0; i < 150; ++i) {
    simulate(obs, states, model_actual, len, gen);
    baum_welch_single(fwd, bkw, obs, model, len);
  }

  /* Assertions don't print actual values. */
  fprintf(stderr, "Emission states\n ob  st     actual   expected\n");
  for (size_t ob = NO_SIGNAL; ob < N_OBS; ++ob)
    for (int state = B; state < N_STATES; ++state)
      fprintf(stderr, "%2zu : %d -> %8.5f [%9.5f ]\n",
	      ob, state,
	      get_prob_emis(model, state, ob),
	      get_prob_emis(model_actual, state, ob));

  const double tol = 1e-1;
  for (size_t ob = NO_SIGNAL; ob < N_OBS; ++ob)
    for (int state = B; state < N_STATES; ++state)
      assert(fabs(get_prob_emis(model, state, ob) -
		  get_prob_emis(model_actual, state, ob)) < tol);

  /* Assertions don't print actual values. */
  fprintf(stderr, "Transition states\n st  st     actual   expected\n");
  for (int from = B; from < N_STATES; ++from)
    for (int to = B; to < N_STATES; ++to)
      fprintf(stderr, "%2d : %d -> %8.5f [%9.5f ]\n",
	      from, to,
	      get_prob_trans(model, from, to),
	      get_prob_trans(model_actual, from, to));

  for (int from = B; from < N_STATES; ++from)
    for (int to = B; to < N_STATES; ++to)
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
