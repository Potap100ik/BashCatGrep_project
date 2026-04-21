#ifndef COMMON_H
#define COMMON_H
// #define PRINT_INSIDE

#include <stdbool.h>
#include <stdio.h>

enum enum_err_grep_cat {
  ERR_NO_ERROR = 0,
  ERR_FILEOPEN,
  ERR_FILE_MISS,
  ERR_ARG_WRONG,
  ERR_PAT_COMPILE,
  ERR_MEM_ALLOC
};
long filesize(FILE *file);
void printerror(const char *program_name, const int err_return,
                const char *msg);
#endif /* COMMON_H */