#include <stdlib.h>	   /* EXIT_SUCCESS, EXIT_FAILURE */

#include <check.h>

Suite* suite_model();
Suite* suite_ptr();
Suite* suite_viterbi();

Suite* suite_empty()
{
  Suite* suite;
  /* Adds a newline for consistent test output. */
  suite = suite_create("");
  return suite;
}

int main()
{
  int n_failed;
  SRunner* runner;

  runner = srunner_create(suite_empty());
  srunner_add_suite(runner, suite_model());
  srunner_add_suite(runner, suite_ptr());
  srunner_add_suite(runner, suite_viterbi());

  srunner_run_all(runner, CK_NORMAL);
  n_failed = srunner_ntests_failed(runner);
  srunner_free(runner);
  
  return n_failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
