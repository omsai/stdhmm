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
      double sum = 0;
      for (model_n_t state_prev = 0; state_prev < get_n_states(hmm);
	   ++state_prev) {
	sum +=
	  exp(matrix->cells[state_prev][i-1] +
	      get_prob_trans(hmm, state_prev, state));
      }
      matrix->cells[state][i] = log(sum) + get_prob_emis(hmm, state, obs[i]);
    }
  }
}

/* Backward algorithm */
void
backward_fill_matrix(matrix_t* matrix, int* obs, model_t* hmm, size_t len)
{
  /* Last column is log(1). */
  for (model_n_t state = 0; state < get_n_states(hmm); ++state) {
    matrix->cells[state][len-1] = 0;
  }

  /* Propagate remaining columns. */
  for (int i = len - 2; i >= 0; --i) {
    /* Sum the product of transition edges with the previous column,
     * then multiply with emission. */
    for (model_n_t state = 0; state < get_n_states(hmm); ++state) {
      double sum = 0;
      for (model_n_t state_next = 0; state_next < get_n_states(hmm);
	   ++state_next) {
	sum +=
	  exp(get_prob_trans(hmm, state, state_next) +
	      get_prob_emis(hmm, state_next, obs[i+1]) +
	      matrix->cells[state_next][i+1]);
      }
      matrix->cells[state][i] = log(sum);
    }
  }
  /* Don't calculate the -1 column because it's not used in any Baum-Welch
   * updates for emissions or transitions.  A unit test separately calculates
   * the -1 column to confirm equate the forward and backward total
   * probabilities. */
}
