#include "flags.h"

#ifndef FILES_OPERATIONS_H

#define FILES_OPERATIONS_H

void find_files(Flags flags, int argc, char **argv);
void output_file(const char *filename, Flags flags, int *number_string,
                 int *before_symb);
void abuse_func(Flags flags, int *before_symb, int ch, int *number_string);

#endif