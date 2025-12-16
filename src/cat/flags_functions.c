#include <stdio.h>

#include "flags.h"

void flag_v(int* ch) {
  if (*ch >= 0 && *ch <= 31 && *ch != 9 && *ch != 10) {
    *ch += 64;
  } else if (*ch == 127) {
    *ch = *ch - 127 + 64;
  } else if (*ch > 126 && *ch < 160) {
    *ch = *ch - 128 + 64;
    printf("M-^");
  }
}

void flag_e(Flags flags, int* ch) {
  if (*ch == '\n' && flags.e) {
    printf("$");
  }
  if (flags.v) {
    flag_v(ch);
  }
}

void flag_t(Flags flags, int* ch) {
  if (*ch == '\t' && flags.t) {
    *ch = '^';
    putchar(*ch);
    *ch = 'I';
  }
  if (flags.v) {
    flag_v(ch);
  }
}