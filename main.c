#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "%s: invalid number of arguments\n", argv[0]);
    return 1;
  }

  printf("  .globl main\n");
  printf("main:\n");
  // for now we assert that a program's return value shall be stored
  // in x
  printf("  mov x %d\n", atoi(argv[1]));
  return 0;
}
