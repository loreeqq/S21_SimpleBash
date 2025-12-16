#include "files_operations.h"
#include "flags_functions.h"
#include "struct_operations.h"

int main(int argc, char *argv[]) {
  Flags flags;
  if (argc >= 2) {
    struct_init(&flags);
    update_struct(&flags, argc, argv);
    find_files(flags, argc, argv);
  }

  return 0;
}