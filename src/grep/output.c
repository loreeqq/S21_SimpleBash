#include <regex.h>
#include <stdio.h>
#include <string.h>

#include "flags.h"
#include "option_func.h"
#include "parsing_func.h"

void output_strings(FILE *file, Flags *flags, regex_t *regex,
                    const char *filename) {
  char str[2048];
  int string_number = 0;
  int matched_count = 0;
  int file_matched = 0;
  regmatch_t match;

  while (fgets(str, sizeof(str), file) != NULL) {
    int matched = 0;
    string_number++;

    for (int i = 0; i < flags->patterns_count; i++) {
      int rc = regexec(&regex[i], str, 1, &match, 0);
      if (rc == 0) {
        matched = 1;
        break;
      }
    }

    if (flags->v) matched = !matched;

    if (!matched) continue;

    file_matched = 1;

    if (flags->l) {
      continue;
    }

    if (flags->c) {
      matched_count++;
      continue;
    }

    if (flags->o) {
      o_flag(flags, str, regex, string_number, filename);
    } else {
      if (flags->n) printf("%d:", string_number);
      if (!flags->h && flags->files_count > 1) printf("%s:", filename);

      fputs(str, stdout);

      size_t len = strlen(str);
      if (len == 0 || str[len - 1] != '\n') putc('\n', stdout);
    }
  }

  if (flags->l && file_matched)
    printf("%s\n", filename);
  else if (flags->c)
    printf("%d\n", matched_count);
}

void handling_args(const char *filename, Flags *flags) {
  FILE *file = fopen(filename, "r");

  if (!file) {
    if (!flags->s)
      printf("s21_grep: %s: No such file or directory\n", filename);
    return;
  }

  regex_t regex[flags->patterns_count];

  for (int i = 0; i < flags->patterns_count; i++) {
    regcomp(&regex[i], (flags->patterns_array)[i], flags->i ? REG_ICASE : 0);
  }

  output_strings(file, flags, regex, filename);

  for (int i = 0; i < flags->patterns_count; i++) {
    regfree(&regex[i]);
  }

  fclose(file);
}