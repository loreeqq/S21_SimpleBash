#ifndef FLAGS_STRUCT_H

#define FLAGS_STRUCT_H

typedef struct {
  int b;  // Нумерует непустые строки
  int e;  // Отображает символы конца строки как $ -v в комплекте
  int n;  // Нумерует все входные строки
  int s;  // Сжимает несколько смежных пустых строк
  int t;  // Отображает табы как ^I -v в комплекте
  int v;  // Показывает скрытые символы
  int first_file;
} Flags;

#endif