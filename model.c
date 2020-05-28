/* Alphabetize, unless there's a compelling reason. */
#include <math.h>		/* exp */
#include <stdio.h>		/* printf */
#include <stdlib.h>		/* malloc */

#include "model.h"
#include "ptr.h"

/* Hidden Markov model. */

/* Use 1.0 for NA value because it's out of log range (-Inf, 0].  */
const double NULL_PROB = 1.0;

struct model_st {
  model_n_t n_states;
  model_n_t n_obs;
  /* Don't use multi-dimensional arrays; instead dynamically allocate as
     advised by Kelly and Pohl's "A Book on C" 4th edition in chapter 12,
     section 6, on page 571. */
  double** trans;
  double** emis;
  double* start;
};

int model_validate(model_t* hmm);
int
model_init(model_t** hmm,
	   const double trans[],
	   const double emis[],
	   const double start[],
	   const model_n_t n_states,
	   const model_n_t n_obs)
{
  *hmm = malloc(sizeof(model_t));
  check_ptr(hmm, "hmm");

  (*hmm)->n_states = n_states;
  (*hmm)->n_obs = n_obs;

  (*hmm)->trans = malloc(sizeof(double*) * n_states);
  check_ptr((*hmm)->trans, "trans");
  for (model_n_t from = 0; from < n_states; ++from) {
    (*hmm)->trans[from] = malloc(sizeof(double) * n_states);
    check_ptr((*hmm)->trans[from], "trans");
    for (model_n_t to = 0; to < n_states; ++to)
      (*hmm)->trans[from][to] = trans[from * n_states + to];
  }

  (*hmm)->emis = malloc(sizeof(double*) * n_states);
  check_ptr((*hmm)->emis, "emis");
  for (model_n_t state = 0; state < (*hmm)->n_states; ++state) {
    (*hmm)->emis[state] = malloc(sizeof(double) * n_obs);
    check_ptr((*hmm)->emis[state], "emis");
    for (model_n_t obs = 0; obs < (*hmm)->n_obs; ++obs)
      (*hmm)->emis[state][obs] = emis[state * n_obs + obs];
  }

  (*hmm)->start = malloc(sizeof(double) * n_states);
  check_ptr((*hmm)->start, "start");
  for (model_n_t state = 0; state < (*hmm)->n_states; ++state)
    (*hmm)->start[state] = start[state];

#ifdef DEBUG
  printf("Initialized hmm.\n");
#endif  /* DEBUG */

  int ret = model_validate(*hmm);
  if (ret != 0)
    model_destroy(hmm);
  return ret;
}

void model_destroy(model_t** hmm)
{
  for (model_n_t state = 0; state < (*hmm)->n_states; ++state) {
    free((*hmm)->trans[state]);
    free((*hmm)->emis[state]);

    (*hmm)->trans[state] = NULL;
    (*hmm)->emis[state] = NULL;
  }
  free((*hmm)->trans);
  free((*hmm)->emis);
  free((*hmm)->start);

  (*hmm)->trans = NULL;
  (*hmm)->emis = NULL;
  (*hmm)->start = NULL;

  free(*hmm);
  *hmm = NULL;

#ifdef DEBUG
  printf("Freed hmm.\n");
#endif  /* DEBUG */
}

int
model_validate(model_t* hmm)
{
  int is_valid = 1;
  /* Ensure probability rows sum to 1. */
  for (model_n_t from = 0; from < hmm->n_states; ++from) {
    double sum = 0;
    for (model_n_t to = 0; to < hmm->n_states; ++to)
      if (hmm->trans[from][to] != NULL_PROB)
	sum += exp(hmm->trans[from][to]);
    if (sum != 1) {
      is_valid = 0;
#ifndef HIDE_ERRORS
      printf("Error: Transition probabilities for "
	     "state %d sum to %.7f instead of 1!\n", from, sum);
#endif /* HIDE_ERRORS */
    }
  }

  for (model_n_t state = 0; state < hmm->n_states; ++state) {
    double sum = 0;
    for (model_n_t obs = 0; obs < hmm->n_obs; ++obs)
      if (hmm->emis[state][obs] != NULL_PROB)
	sum += exp(hmm->emis[state][obs]);
    if (sum != 1) {
      is_valid = 0;
#ifndef HIDE_ERRORS
      printf("Error: Emission probabilities for "
	     "state %d sum to %.7f instead of 1!\n", state, sum);
#endif /* HIDE_ERRORS */
    }
  }

  double sum = 0;
  for (model_n_t state = 0; state < hmm->n_states; ++state) {
    if (hmm->start[state] != NULL_PROB)
      sum += exp(hmm->start[state]);
  }
  if (sum != 1) {
    is_valid = 0;
#ifndef HIDE_ERRORS
    printf("Error: Starting probabilities sum to %.7f instead of 1!\n", sum);
#endif /* HIDE_ERRORS */
  }

  /* Return 0 if valid or 1 if not. */
  return ! is_valid;
}

model_n_t
get_n_states(model_t* hmm)
{
  return hmm->n_states;
}

double
get_prob_start(model_t* hmm, model_n_t state)
{
  return hmm->start[state];
}

double
get_prob_trans(model_t* hmm, model_n_t from, model_n_t to)
{
  return hmm->trans[from][to];
}

double
get_prob_emis(model_t* hmm, model_n_t state, model_n_t obs)
{
  return hmm->emis[state][obs];
}
