/* Alphabetize, unless there's a compelling reason. */
#include <errno.h>		/* errno */
#include <stdio.h>		/* printf */
#include <stdlib.h>		/* exit */
#include <string.h>		/* strerrno */

#include "ptr.h"

void
check_ptr(void* ptr, const char* name) {
  if (ptr == NULL) {
    int err = errno;
    printf("Error  : Failed to allocate memory for %s\nReason : %s\n",
	   name, strerror(err));
    exit(1);
  }
}
