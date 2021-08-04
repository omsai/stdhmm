#include <math.h>		/* fabs, fmax, exp, log1p */

#include "log_sum_exp-internal.h"

/* See recursive implementation in https://rpubs.com/FJRubio/LSE */
double
log_sum_exp(double x, double y)
{
  return fmax(x, y) + log1p(exp(-fabs(x - y)));
}
