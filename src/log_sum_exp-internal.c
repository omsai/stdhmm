#include <math.h>		/* fabs, exp, log1p */

#include "log_sum_exp-internal.h"

/* See recursive implementation in https://rpubs.com/FJRubio/LSE */
double
log_sum_exp(double x, double y)
{
  /* Force x >= y. */
  if (y > x) {
    double swap = x;
    x = y;
    y = swap;
  }
  return x + log1p(exp(-fabs(x - y)));
}
