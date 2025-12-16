#include "flags.h"

#ifndef PARSING_FUNC_H

#define PARSING_FUNC_H

void parsing(int argc, char *argv[], Flags *flags);
void add_pattern(Flags *flags, const char *pattern);
void free_patterns(Flags *flags);

#endif