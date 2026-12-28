#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if (argc != 2) {
    fprintf(2, "usage: test_scheduler tickets\n");
    exit(1);
  }

  int tickets = atoi(argv[1]);
  if (settickets(tickets) < 0) {
    fprintf(2, "test_scheduler: invalid tickets %d\n", tickets);
    exit(1);
  }

  while (1) {
  }

  exit(0);
}
