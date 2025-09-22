#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "%s: invalid number of arguments\n", argv[0]);
    return 1;
  }

  char *p = argv[1];

  printf("  .globl main\n");
  printf("main:\n");
  // put operand in x
  printf("  mov alua %ld\n", strtol(p, &p, 10));

  while (*p) {
    if (*p == '+') {
      p++;
      // add the next operand to x
      printf("  mov alus %%add\n");
      printf("  mov alua x\n");
      printf("  mov alub %ld\n", strtol(p, &p, 10));
      printf("  mov x aluc\n", strtol(p, &p, 10));
      continue;
    }

    if (*p == '-') {
      p++;

      // put the next operand in r
      {
          // read the operand and flip its bits
          printf("  mov alus %%xor\n");
          printf("  mov alua 0xff\n");
          printf("  mov alub %ld\n", strtol(p, &p, 10));
          printf("  mov r aluc\n");

          // now add one
          printf("  mov alus %%add\n");
          printf("  mov alua 1\n");
          printf("  mov alub r\n");
          printf("  mov r aluc\n");
      }

      // operand is negated, add it to x
      // printf("  mov alus %%add\n");
      printf("  mov alua x\n");
      printf("  mov alub r\n");
      printf("  mov x aluc\n");
      continue;
    }

    fprintf(stderr, "unexpected character: '%c'\n", *p);
    return 1;
  }

  printf("  ret\n");
  return 0;
}
