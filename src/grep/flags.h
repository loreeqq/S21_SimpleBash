#ifndef FLAGS_H

#define FLAGS_H

typedef struct {
  int e;
  int i;
  int v;
  int c;
  int l;
  int n;
  int h;
  int s;
  int f;
  int o;
  int patterns_count;
  int files_count;
  char **patterns_array;
  char **files_array;
} Flags;

#endif