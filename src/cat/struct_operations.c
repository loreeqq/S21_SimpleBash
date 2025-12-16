#include <stdio.h>
#include <string.h>

#include "flags.h"

void struct_init(Flags *flags) {
  flags->b = 0;
  flags->e = 0;
  flags->n = 0;
  flags->s = 0;
  flags->t = 0;
  flags->v = 0;
  flags->first_file = 1;
}

void parsing_short_flags(Flags *flags, char **argv, int i, int *error) {
  int j = 1;
  while (argv[i][j] != '\0') {
    char symb = argv[i][j];
    switch (symb) {
      case 'b':
        flags->b = 1;
        break;

      case 'e':
        flags->e = 1;
        flags->v = 1;
        break;

      case 'n':
        flags->n = 1;
        break;

      case 's':
        flags->s = 1;
        break;

      case 't':
        flags->t = 1;
        flags->v = 1;
        break;

      case 'v':
        flags->v = 1;
        break;

      case 'E':
        flags->e = 1;
        break;

      case 'T':
        flags->t = 1;
        break;

      default:
        printf("s21_cat: invalid key — «%c»", symb);
        *error = 1;
        break;
    }
    j++;
  }
}

void parsing_long_flags(Flags *flags, char **argv, int i, int *error) {
  if (strcmp(argv[i], "--number-nonblank") == 0)
    flags->b = 1;
  else if (strcmp(argv[i], "--number") == 0)
    flags->n = 1;
  else if (strcmp(argv[i], "--squeeze-blank") == 0)
    flags->s = 1;
  else {
    *error = 1;
    printf("s21_cat: unrecognized parameter - «%s»", argv[i]);
  }
}

void update_struct(Flags *flags, int argc, char **argv) {
  int error = 0;
  int i;
  for (i = 1; i < argc; i++) {
    if (argv[i][0] == '-' && argv[i][1] != '-') {
      parsing_short_flags(flags, argv, i, &error);
    } else if (argv[i][0] == '-' && argv[i][1] == '-' && argv[i][2] != '-') {
      parsing_long_flags(flags, argv, i, &error);
    } else if (argv[i][0] == '-' && argv[i][1] == '-' && argv[i][2] == '-')
      error = 1;
    else
      break;
  }

  flags->first_file = i;
}