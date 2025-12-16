#include <getopt.h>
#include <regex.h>
#include <stdio.h>
#include <string.h>

#include "flags.h"
#include "parsing_func.h"

void f_flag(Flags *flags) {
  FILE *pattern_file = fopen(optarg, "r");
  char pattern_line[2048];

  if (!pattern_file) {
    if (!flags->s) printf("s21_grep: %s: No such file or directory\n", optarg);
    return;
  }

  while (fgets(pattern_line, sizeof(pattern_line), pattern_file) != NULL) {
    int pos = (strlen(pattern_line) - 1);

    if (pattern_line[pos] == '\n') pattern_line[pos] = '\0';

    if (strlen(pattern_line) == 0) continue;

    add_pattern(flags, pattern_line);
  }

  fclose(pattern_file);
}

void o_flag(const Flags *flags, char *str, regex_t *regex, int string_number,
            const char *filename) {
  char *ptr = str;

  while (1) {
    int found_any = 0;
    regmatch_t left_match;

    for (int i = 0; i < flags->patterns_count; i++) {
      regmatch_t m;
      int rc = regexec(&regex[i], ptr, 1, &m, 0);
      if (rc != 0) continue;

      if (!found_any || m.rm_so < left_match.rm_so) {
        found_any = 1;
        left_match = m;
      }
    }

    if (!found_any) break;

    if (!flags->h && flags->files_count > 1 && flags->n) {
      printf("%s:%d:%.*s\n", filename, string_number,
             (int)(left_match.rm_eo - left_match.rm_so),
             ptr + left_match.rm_so);
    } else if (!flags->h && flags->files_count > 1) {
      printf("%s:%.*s\n", filename, (int)(left_match.rm_eo - left_match.rm_so),
             ptr + left_match.rm_so);
    } else if (flags->n) {
      printf("%d:%.*s\n", string_number,
             (int)(left_match.rm_eo - left_match.rm_so),
             ptr + left_match.rm_so);
    } else {
      printf("%.*s\n", (int)(left_match.rm_eo - left_match.rm_so),
             ptr + left_match.rm_so);
    }

    ptr += left_match.rm_eo;
    if (left_match.rm_eo == 0) ptr++;
  }
}