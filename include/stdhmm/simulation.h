#ifndef SIMULATION_H
#define SIMULATION_H

/* Simulate from Hidden Markov model. */

#include <stddef.h>		/* size_t */

#include "model.h"		/* model_t */

void simulate(model_t *hmm, size_t *obs, size_t *state, size_t len,
	      size_t reps, unsigned long seed);

#endif	/* SIMULATION_H */
