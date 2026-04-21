#ifndef CAT_ARGS_H
#define CAT_ARGS_H

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../common/arr_str.h"
#include "../common/common.h"

// доступные для обработки параметрами -vte escape-последовательности
#define BUFF_SIZE 4096  // 4
#define NUM_SPACE_LEN 6  // отступ при нумерации флагами -b -n

struct cat_param_modes {
  bool n;  //-n num_all;
  bool b;  //-b num_nonblank;
  bool t;  //-t tab;
  bool e;  //-e end_line;
  bool s;  //-s squeeze_blank;
  bool v;  //-v
};
struct cat_file_args {
  const struct cat_param_modes *md;
  size_t bytes_read;
  size_t line_count;
  size_t n_count;
  size_t start_offset;
  bool flag_prev_char_n;
  bool flag_newline;
};

int program_args_parce(int argc, char *argv[], struct arr_str *filenames_ptr,
                       struct cat_param_modes *cat_param_ptr);

// идентификация аргумметнов комадной строки
int cat_args_parce(const char *arg, struct cat_param_modes *cat_param_ptr);
int arguments_posix(const char arg_c, struct cat_param_modes *md);
// input: "text"
int arguments_gnu(const char *arg, struct cat_param_modes *md);
int file_check(const char *arg, struct arr_str *filenames_ptr);

// идентификация аргументов командной строки (разделение на параметры и файлы)
int file_print(const struct arr_str *filenames_ptr,
               struct cat_param_modes *cat_param_ptr);

// основная обработка файла - чтение кусками размером BUFF_SIZE
int cat_file(FILE *file, const struct cat_param_modes *md,
             struct cat_file_args *cfa_ptr);

// вывод нумерации для каждой линии из файла
void cat_linenum(const struct cat_file_args *cfa_ptr, bool flag_write_newline);
// вывод данных между escape последовательностями
void cat_write_buff(const char *buffer, struct cat_file_args *cfa_ptr,
                    const size_t *end_offset);

// работа с escape последовательностями
void cat_esc(const char *str);
static inline const char *cat_endline(bool flag);
static inline const char *cat_tab(bool v);

// вывод esc знака
void cat_esc_print(char *buffer, struct cat_file_args *cfa_ptr,
                   const size_t *i);
void find_esc(char *buffer, struct cat_file_args *cfa_ptr, const size_t *i);
void cat_newline(const char *buffer, struct cat_file_args *cfa_ptr,
                 const size_t *end_offset);
void cfa_init(struct cat_file_args *cf_arg);
void cat_write_line(char *buffer, struct cat_file_args *cfa_ptr);
#ifdef PRINT_INSIDE
void print_cat(const struct cat_param_modes *cat_param_ptr);
#endif

#endif /* CAT_ARGS_H */