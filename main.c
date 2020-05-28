/*
Viterbi algorithm from Wikipedia rewritten from Python to C.

Please follow GNU C coding standards https://www.gnu.org/prep/standards/
*/

/* Alphabetize, unless there's a compelling reason. */
#include <math.h>		/* log1p */
#include <stdio.h>		/* printf */
#include <stdlib.h>		/* malloc, free, exit */

#include "model.h"		/* model_t */
#include "ptr.h"		/* check_ptr */
#include "viterbi.h"		/* viterbi */

int
main() {
  int ret = 1;
  enum { NORMAL, COLD, DIZZY, N_OBS };
  enum { HEALTHY, FEVER, N_STATES };
  const double trans[] = { log1p(0.7), log1p(0.3),
			   log1p(0.4), log1p(0.6) };
  const double emis[] = { log1p(0.5), log1p(0.4), log1p(0.1),
			  log1p(0.1), log1p(0.3), log1p(0.6) };
  const double start[] = { log1p(0.6), log1p(0.4) };
  model_t* model = NULL;
  ret = model_init(&model, trans, emis, start, N_STATES, N_OBS);
  if (ret != 0) {
    printf("Error: Invalid model!\n");
    exit(EXIT_FAILURE);
  }

  size_t len = 3;
  int* observations = malloc(sizeof(int[len]));
  check_ptr(observations, "observations");
  int* hidden_states = malloc(sizeof(int[len]));
  check_ptr(hidden_states, "hidden_states");

  observations[0] = NORMAL;
  observations[1] = COLD;
  observations[2] = DIZZY;
  viterbi(hidden_states, observations, model, len);

  printf("The hidden states are: ");
  const char* states[] = { "healthy", "fever" };
  for (size_t i = 0; i < len; ++i) {
    printf("%s", states[hidden_states[i]]);
    if (i < len - 1)
      printf(", ");
  }
  printf("\n");

  free(hidden_states);
  free(observations);
  model_destroy(&model);

  return 0;
}
