#include "common.h"

#include <stdbool.h>
#include <stdio.h>

long filesize(FILE *file) {
  long fs = -1;
  if (file != NULL) {
    long offset = ftell(file);
    fseek(file, 0, SEEK_END);  // перемещаемся в конец
    fs = ftell(file);  // узнаём позицию — это размер файла в байтах
    fseek(file, offset, SEEK_SET);  // возвращаемся в начало, если будем читать
  }
  return fs;
}

void printerror(const char *program_name, const int err_return,
                const char *msg) {
  fprintf(stdout, "%s:(error): ", program_name);
  switch (err_return) {
    case ERR_FILEOPEN:
      fprintf(stdout, "ошибка при открытии файла [%s]\n", msg);
      break;
    case ERR_FILE_MISS:
      fprintf(stdout, "отсутствуют файлы для чтения\n");
      break;
    case ERR_ARG_WRONG:
      fprintf(stdout, "ошибка при чтении аргумента[%s]\n", msg);
      break;
    case ERR_PAT_COMPILE:
      fprintf(stdout, "ошибка компиляции паттерна [%s]\n", msg);
      break;
    case ERR_MEM_ALLOC:
      fprintf(stdout, "ошибка выделения памяти [%s]\n", msg);
      break;
  }
}
