#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "flags.h"
#include "flags_functions.h"

void abuse_func(Flags flags, const int *before_symb, int ch,
                int *number_string) {
  if ((flags.n && *before_symb == '\n' && !flags.b) ||
      (flags.b && *before_symb == '\n' && ch != '\n')) {
    (*number_string)++;
    printf("%6d\t", *number_string);
  }
}

void output_file(const char *filename, Flags flags, int *number_string,
                 int *before_symb) {
  FILE *file = fopen(filename, "r");
  int ch;

  if (file != NULL) {
    int count = 0;
    while ((ch = fgetc(file)) != EOF) {
      if (flags.s && ch == '\n' && *before_symb == '\n')
        count++;
      else
        count = 0;

      if (count <= 1) {
        abuse_func(flags, before_symb, ch, number_string);

        if (flags.v) flag_v(flags, &ch);

        flag_e(flags, &ch);
        flag_t(flags, &ch);
        putchar(ch);
        *before_symb = ch;
      } else
        continue;
    }
    fclose(file);
  } else
    printf("s21_cat: %s: No such file or directory\n", filename);
}

void find_files(Flags flags, int argc, char **argv) {
  int number_string = 0;
  int before_symb = '\n';
  for (int i = flags.first_file; i < argc; i++) {
    char *filename = (char *)malloc(sizeof(char) * strlen(argv[i]));
    strcpy(filename, argv[i]);
    if (filename[0] != '-') {
      output_file(filename, flags, &number_string, &before_symb);
    }
    free(filename);
  }
}