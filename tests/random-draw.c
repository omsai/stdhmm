#include <assert.h>		/* assert */
#include <limits.h>		/* ULONG_MAX */
#include <locale.h>		/* setlocale */
#include <math.h>		/* fabs */
#include <stdio.h>		/* fprintf */
#include <stdlib.h>		/* NULL */

#include "random-internal.h"	/* random_init random_draw random_destroy */

int
main () {
  prng_t* gen = NULL;
  random_init(&gen, 123);

  /* Continuous uniform [0, 1] distribution. */
  size_t N = 100000;
  double sum = 0.0;
  for (size_t i = 0; i < N; ++i) {
    sum += random_draw(&gen) * 1.0 / ULONG_MAX;
  }
  double avg = sum / N;
  setlocale(LC_NUMERIC, ""); /* Add locale commas between large integer. */
  fprintf(stderr, "Average of %'zu draws from uniform [0, 1] = %f\n", N, avg);
  double tol = 1e-3;
  assert(fabs(avg - 0.5) < tol);

  /* Discrete uniform {0, 1, ..., 8} distribution. */
  N = 1000000;
  sum = 0.0;
  for (size_t i = 0; i < N; ++i) {
    sum += (random_draw(&gen) % 9) * 1.0;
  }
  avg = sum / N;
  fprintf(stderr, "Average of %'zu draws from {0, 1, ..., 8} = %f\n", N, avg);
  assert(fabs(avg - 4) < tol);

  random_destroy(&gen);
}
