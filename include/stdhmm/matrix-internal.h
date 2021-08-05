#ifndef MATRIX_INTERNAL_H
#define MATRIX_INTERNAL_H

#include <stddef.h>		/* size_t */

typedef struct matrix_st {
  size_t len;
  size_t n_rows;
  double** cells;
} matrix_t;

void matrix_init(matrix_t** matrix, size_t n_rows, size_t len);
void matrix_destroy(matrix_t** matrix);

#endif  /* MATRIX_INTERNAL_H */
