#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if (argc != 2) {
    fprintf(2, "Usage: psfilter <state>\n1 - USED\n2 - SLEEPING\n3 - RUNNABLE\n4 - RUNNING\n5 - ZOMBIE\n");
    exit(1);
  }
  int state = parse_uint_arg(argv[1], 5);
  if (state < 1) {
    fprintf(2, "Error: Invalid process state.\n");
    exit(1);
  }
  int count = psfilter(state);
  if (count < 0) {
    fprintf(2, "Error: Invalid process state.\n");
    exit(1);
  }
  if (count == 0)
    printf("No matching processes found.\n");
  printf("Total matching processes: %d\n", count);
  exit(0);
}
