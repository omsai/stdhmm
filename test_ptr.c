#include <limits.h>		/* SIZE_MAX */
#include <stdlib.h>		/* malloc, free */

#include <check.h>

#include "ptr.h"

START_TEST(check_ptr_allows_tiny_malloc)
{
  char* tiny = malloc(sizeof(char));
  check_ptr(tiny, "tiny");
  ck_assert_ptr_nonnull(tiny);
  free(tiny);
}
END_TEST

START_TEST(check_ptr_exits_too_big_malloc)
{
  char* too_big = malloc(SIZE_MAX /2);
  check_ptr(too_big, "too_big");
}
END_TEST
  
Suite* suite_ptr()
{
  Suite* suite;
  suite = suite_create("ptr");

  TCase* limits;
  limits = tcase_create("limits");
  tcase_add_test(limits, check_ptr_allows_tiny_malloc);
  tcase_add_exit_test(limits, check_ptr_exits_too_big_malloc, EXIT_FAILURE);
  suite_add_tcase(suite, limits);

  return suite;
}
