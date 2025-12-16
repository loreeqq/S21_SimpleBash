#include <regex.h>

#include "flags.h"

#ifndef OPTION_FUNC_H

#define OPTION_FUNC_H

void f_flag(Flags *flags);
void o_flag(Flags *flags, char *str, regex_t *regex, int string_number,
            const char *filename);

#endif