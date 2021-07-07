/* Alphabetize, unless there's a compelling reason. */
#include <math.h>		/* exp, log */

#include "matrix-internal.h"

/* Forward algorithm */

void
forward_fill_matrix(matrix_t* matrix, int* obs, model_t* hmm, size_t len)
{
  /* First column is product of the starting probability and emissions. */
  for (model_n_t state = 0; state < get_n_states(hmm); ++state) {
    matrix->cells[state][0] =
      get_prob_start(hmm, state) +
      get_prob_emis(hmm, state, obs[0]);
  }

  /* Propagate remaining columns. */
  for (size_t i = 1; i < len; ++i) {
    /* Sum the product of transition edges with the previous column,
     * then multiply with emission. */
    for (model_n_t state = 0; state < get_n_states(hmm); ++state) {
      double sum_trans = 0;
      for (model_n_t state_prev = 0; state_prev < get_n_states(hmm);
	   ++state_prev) {
	sum_trans +=
	  exp(matrix->cells[state_prev][i-1] +
	      get_prob_trans(hmm, state_prev, state));
      }
      matrix->cells[state][i] = log(sum_trans) + get_prob_emis(hmm, state, obs[i]);
    }
  }
}
