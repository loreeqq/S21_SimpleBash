#include <getopt.h>
#include <stdio.h>

#include "flags.h"
#include "option_func.h"
#include "parsing_func.h"

void init_struct(Flags *flags) {
  flags->e = 0;
  flags->i = 0;
  flags->v = 0;
  flags->c = 0;
  flags->l = 0;
  flags->n = 0;
  flags->h = 0;
  flags->s = 0;
  flags->f = 0;
  flags->o = 0;
  flags->patterns_count = 0;
  flags->patterns_array = NULL;
  flags->files_array = NULL;
}

void switch_function(Flags *flags, int result) {
  switch (result) {
    case 'e':
      add_pattern(flags, optarg);
      flags->e = 1;
      break;

    case 'f':
      f_flag(flags);
      flags->f = 1;
      break;

    case 'i':
      flags->i = 1;
      break;
    case 'v':
      flags->v = 1;
      break;
    case 'c':
      flags->c = 1;
      break;
    case 'l':
      flags->l = 1;
      break;
    case 'n':
      flags->n = 1;
      break;
    case 'h':
      flags->h = 1;
      break;
    case 's':
      flags->s = 1;
      break;
    case 'o':
      flags->o = 1;
      break;
    default:
      break;
  }
}