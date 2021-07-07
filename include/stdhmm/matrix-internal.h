#ifndef MATRIX_INTERNAL_H
#define MATRIX_INTERNAL_H

#include <stddef.h>		/* size_t */

#include "model.h"		/* model_t */

typedef struct matrix_st {
  size_t len;
  size_t n_rows;
  double** cells;
} matrix_t;

void matrix_init(matrix_t** matrix, size_t n_rows, size_t len);
void matrix_destroy(matrix_t** matrix);

void forward_fill_matrix(matrix_t* matrix, int* obs, model_t* hmm, size_t len);
void backward_fill_matrix(matrix_t* matrix, int* obs, model_t* hmm, size_t len);

#endif  /* MATRIX_INTERNAL_H */
