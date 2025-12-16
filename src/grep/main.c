#include <getopt.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "flags.h"
#include "option_func.h"
#include "parsing_func.h"
#include "struct_func.h"

int main(int argc, char *argv[]) {
  Flags flags;
  init_struct(&flags);
  parsing(argc, argv, &flags);
  free_patterns(&flags);

  return 0;
}