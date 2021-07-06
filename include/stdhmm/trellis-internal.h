#ifndef TRELLIS_INTERNAL_H
#define TRELLIS_INTERNAL_H

#include <stddef.h>		/* size_t */

#include "model.h"		/* model_t */

typedef struct trellis_node_st {
  int prev;
  double log_prob;
} trellis_node_t;

typedef struct trellis_st {
  size_t len;
  model_n_t n_states;
  trellis_node_t** nodes;
} trellis_t;

void trellis_init(trellis_t** trellis, model_n_t n_states, size_t len);
void trellis_destroy(trellis_t** trellis);
void viterbi_fill_trellis(trellis_t* trellis, int* obs, model_t* hmm,
			  size_t len);
void viterbi_choose_path(int* ret, trellis_t* trellis, model_n_t n_states,
			 size_t len);
void forward_fill_trellis(trellis_t* trellis, int* obs, model_t* hmm,
			  size_t len);
void backward_fill_trellis(trellis_t* trellis, int* obs, model_t* hmm,
			   size_t len);

#endif /* TRELLIS_INTERNAL_H */
