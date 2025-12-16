#include <getopt.h>
#include <stdlib.h>
#include <string.h>

#include "flags.h"
#include "output.h"
#include "struct_func.h"

void add_pattern(Flags *flags, const char *pattern) {
  int new_count = flags->patterns_count + 1;

  flags->patterns_array =
      realloc(flags->patterns_array, new_count * sizeof(char *));

  flags->patterns_array[flags->patterns_count] = malloc(strlen(pattern) + 1);
  strcpy(flags->patterns_array[flags->patterns_count], pattern);

  flags->patterns_count = new_count;
}

void parsing(int argc, char *argv[], Flags *flags) {
  char *optstring = "e:f:ivclnhso";
  int files_count = 0;
  int result;

  while ((result = getopt(argc, argv, optstring)) != -1) {
    switch_function(flags, result);
  }

  int pattern_start = optind;

  if (flags->patterns_count == 0 && optind < argc) {
    add_pattern(flags, argv[optind]);
    pattern_start++;
  }
  int file_start = pattern_start;
  files_count = argc - file_start;
  flags->files_count = files_count;

  for (int i = file_start; i < argc; i++) {
    handling_args(argv[i], flags);
  }
}

void free_patterns(Flags *flags) {
  for (int i = 0; i < flags->patterns_count; i++) {
    free(flags->patterns_array[i]);
  }
  free(flags->patterns_array);
}

// void add_file(Flags *flags, char *filename, int *ind_file) {

//   flags->files_array = realloc(flags->files_array, flags->files_count *
//   sizeof(char*));

//   flags->files_array[flags->files_count] = malloc(strlen(filename) + 1);
//   strcpy(flags->files_array[flags->files_count - (*ind_file)], filename);
//   (*ind_file)++;
// }

// void files_list_output(Flags *flags) {
//   for (int i = 0; i < flags->files_count; i++) {
//     printf("%s", flags->files_array[i]);
//   }
// }