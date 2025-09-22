#include "chibicc.h"

static int depth;

static void push(void) {
  printf("  mov stack x\n");
  depth++;
}

static void pop(char *arg) {
  printf("  pop %s\n", arg);
  depth--;
}

static void gen_expr(Node *node) {
    switch (node->kind) {
    case ND_NUM:
        printf("  mov x %d\n", node->val);
        return;
    case ND_NEG:
        gen_expr(node->lhs);
        // flip its bits
        printf("  mov alus %%xor\n");
        printf("  mov alua 0xff\n");
        printf("  mov alub x\n");
        printf("  mov x aluc\n");

        // now add one
        printf("  mov alus %%add\n");
        printf("  mov alua 1\n");
        printf("  mov alub x\n");
        printf("  mov x aluc\n");
        return;
    default:
        // fall through
    }

  // right operand goes in r
  // left operand goes in x
  gen_expr(node->rhs);
  push();
  gen_expr(node->lhs);
  pop("r");

  // result goes in x
  switch (node->kind) {
  case ND_ADD:
      // add r to x
      printf("  mov alus %%add\n");
      printf("  mov alua r\n");
      printf("  mov alub x\n");
      printf("  mov x aluc\n");
      return;
  case ND_SUB:
      // subtract r from x
  {
      // first, negate r
      // flip its bits
      printf("  mov alus %%xor\n");
      printf("  mov alua 0xff\n");
      printf("  mov alub r\n");
      printf("  mov r aluc\n");

      // now add one
      printf("  mov alus %%add\n");
      printf("  mov alua 1\n");
      printf("  mov alub r\n");
      printf("  mov r aluc\n");
  }

  // r is negated, add it to x
  printf("  mov alus %%add\n");
  printf("  mov alua x\n");
  printf("  mov alub r\n");
  printf("  mov x aluc\n");
  return;
  case ND_MUL:
      printf("  ; %s:%d TODO implement multiplication\n", __FILE__, __LINE__);
      return;
  case ND_DIV:
      printf("  ; %s:%d  TODO implement division\n", __FILE__, __LINE__);
      return;
  case ND_EQ:
      printf("  ; %s:%d  TODO implement ==\n", __FILE__, __LINE__);
      return;
  case ND_NE:
      printf("  ; %s:%d  TODO implement !=\n", __FILE__, __LINE__);
      return;
  case ND_LT:
      printf("  ; %s:%d  TODO implement <\n", __FILE__, __LINE__);
      return;
  case ND_LE:
      printf("  ; %s:%d  TODO implement <=\n", __FILE__, __LINE__);
      return;
  default:
      // fall through
  }

  error("invalid expression");
}

static void gen_stmt(Node *node) {
  if (node->kind == ND_EXPR_STMT) {
    gen_expr(node->lhs);
    return;
  }

  error("invalid statement");
}

void codegen(Node *node) {
  printf("  .globl main\n");
  printf("main:\n");

  for (Node *n = node; n; n = n->next) {
    gen_stmt(n);
    assert(depth == 0);
  }

  printf("  ; TODO implement return from main\n");
}
