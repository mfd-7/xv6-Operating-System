#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if (argc != 2) {
    fprintf(2, "Usage: sleep <ticks>\n");
    exit(1);
  }
  int ticks = parse_uint_arg(argv[1], __INT_MAX__);
  if (ticks < 0) {
    fprintf(2, "Error: Invalid tick count.\n");
    exit(1);
  }
  exit(sleep(ticks) < 0);
}
