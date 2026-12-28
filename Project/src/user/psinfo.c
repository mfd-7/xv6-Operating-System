#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if (argc != 2) {
    fprintf(2, "Usage: psinfo <pid>\n");
    exit(1);
  }
  int pid = parse_uint_arg(argv[1], __INT_MAX__);
  if (pid <= 0) {
    fprintf(2, "Error: Invalid PID.\n");
    exit(1);
  }
  if (psinfo(pid) < 0) {
    fprintf(2, "Error: Process not found.\n");
    exit(1);
  }
  exit(0);
}
