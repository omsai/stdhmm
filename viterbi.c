/*
Viterbi algorithm from Wikipedia rewritten from Python to C.

Please follow GNU C coding standards https://www.gnu.org/prep/standards/
*/

/* Alphabetize, unless there's a compelling reason. */
#include <errno.h>		/* errno */
#include <math.h>		/* log */
#include <stdlib.h>		/* malloc */
#include <stdio.h>		/* printf */
#include <string.h>		/* strerrno */

/* Hidden Markov model. */

typedef enum { NORMAL, COLD, DIZZY, N_OBS } observation;
typedef enum { NO_PREV_STATE = -1, HEALTHY, FEVER, N_STATES } state;
const double trans[N_STATES][N_STATES] =
  {
   { log(0.7), log(0.3) },
   { log(0.4), log(0.6) }
  };
const double emit[N_STATES][N_OBS] =
  {
   { log(0.5), log(0.4), log(0.1) },
   { log(0.1), log(0.3), log(0.6) }
  };
const double start[N_STATES] = { log(0.6), log(0.4) };

/* Utilities. */

void
check_ptr(void* ptr, const char* name) {
  if (ptr == NULL) {
    int err = errno;
    printf("Error  : Failed to allocate memory for %s\nReason : %s\n",
	   name, strerror(err));
    exit(1);
  }
}

/* Viterbi algorithm. */

typedef struct {
  state prev;
  double log_prob;
} st_trellis;

void
viterbi_fill_trellis(st_trellis (*trellis)[N_STATES], int* obs, size_t len)
{
  /* Initialize starting values. */
  for (int state = 0; state < N_STATES; ++state) {
    trellis[0][state].prev = NO_PREV_STATE;
    trellis[0][state].log_prob = start[state] + emit[state][obs[0]];
  }

  /* Run Viterbi. */
  for (size_t i = 1; i < len; ++i) {
    for (int state_cur = 0; state_cur < N_STATES; ++state_cur) {
      /* For a given state, choose the highest transition probability from the
	 previous states.*/
      double prob_trans_max = (trellis[i-1][0].log_prob +
			       trans[0][state_cur]);
      int prev = 0;
      for (int state_prev = 1; state_prev < N_STATES; ++state_prev) {
	int prob_trans = (trellis[i-1][state_prev].log_prob +
			  trans[state_prev][state_cur]);
	if (prob_trans > prob_trans_max) {
	  prob_trans_max = prob_trans;
	  prev = state_prev;
	}
      }
      /* Add the emission probability. */
      trellis[i][state_cur].prev = prev;
      trellis[i][state_cur].log_prob = (prob_trans_max +
					emit[state_cur][obs[i]]);
    }
  }
#ifdef DEBUG
  for (size_t i = 0; i < len; ++i)
    for (int state = 0; state < N_STATES; ++state)
      printf("i = %zu, state_prev = %+d, state = %d, log_prob = %.7f\n",
	     i, trellis[i][state].prev, state, trellis[i][state].log_prob);
#endif	/* DEBUG */
}

void
viterbi_choose_path(int* ret, st_trellis (*trellis)[N_STATES], size_t len)
{
  /* Get the most probable state from the end. */
  double prob_max = 0.0 - INFINITY;
  int prev = NO_PREV_STATE;
  for (int state = 0; state < N_STATES; ++state)
    if (trellis[len-1][state].log_prob > prob_max) {
      prob_max = trellis[len-1][state].log_prob;
      prev = state;
    }
  ret[len-1] = prev;
  /* Backtrack for most probable states. */
  for (int i = len - 2; i >= 0; --i) {
    ret[i] = trellis[i+1][prev].prev;
    prev = trellis[i+1][prev].prev;
  }
}

void
viterbi(int* ret, int* obs, size_t len)
{
  /* Allocate 2D array. */
  st_trellis (*trellis)[N_STATES] = malloc(sizeof(st_trellis[len][N_STATES]));
  check_ptr(trellis, "trellis");

  viterbi_fill_trellis(trellis, obs, len);
  viterbi_choose_path(ret, trellis, len);

  free(trellis);
}

int
main() {
  size_t len = 3;
  int* observations = malloc(sizeof(int[len]));
  check_ptr(observations, "observations");
  int* hidden_states = malloc(sizeof(int[len]));
  check_ptr(hidden_states, "hidden_states");

  observations[0] = NORMAL;
  observations[1] = COLD;
  observations[2] = DIZZY;
  viterbi(hidden_states, observations, len);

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
  
  return 0;
}
