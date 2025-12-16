#include <regex.h>
#include <stdio.h>

#ifndef OUTPUT_H

#define OUTPUT_H

void output_strings(FILE *file, Flags *flags, regex_t *regex,
                    const char *filename);
void handling_args(const char *filename, Flags *flags);

#endif