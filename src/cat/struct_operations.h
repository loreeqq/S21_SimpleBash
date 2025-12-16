#include "flags.h"

#ifndef STRUCT_OPERATIONS_H

#define STRUCT_OPERATIONS_H

void struct_init(Flags *flags);
void parsing_short_flags(Flags *flags, char **argv, int i, int *error);
void parsing_long_flags(Flags *flags, char **argv, int i, int *error);
void update_struct(Flags *flags, int argc, char **argv);

#endif