#ifndef GREP_ARGS_H
#define GREP_ARGS_H
#include <regex.h>
#include <stdbool.h>

#include "../common/arr_str.h"
#include "../common/common.h"

enum grep_mode {
  GREP_MODE = 0,
  GREP_E_MODE,
  GREP_F_MODE,
  GREP_FILE,
  GREP_ERR = -1
};

struct grep_param_modes {
  bool e;
  bool i;
  bool c;
  bool l;
  bool o;
  bool h;
  bool n;
  bool s;
  bool f;
  bool v;
  bool line_mode;
  bool multifile_mode;
};
int grep_arguments_posix(char arg, struct grep_param_modes *md);

int grep_md_modify(struct grep_param_modes *md, int filenames_ptr_len);
int grep_args(int argc, char *argv[], struct grep_param_modes *md,
              struct arr_str *pattern_ptr, struct arr_str *filenames_ptr);
int file_check(const char *filename, struct arr_str *pattern_ptr,
               struct arr_str *filenames_ptr, int gm, bool *pattern_found,
               bool flag_s);
int pattern_file(FILE *file, struct arr_str *patterns_ptr);
int grep_file(size_t pat_len, FILE *file, const char *filename,
              regex_t *regex_arr, struct grep_param_modes *md);
void grep_preview(bool flag_write_filename, const char *filename, bool flag_n,
                  int line_num);
void reg_error_s(regex_t *regex, int rc, const char *pattern, int err_return,
                 bool flag_s);
void grep_o(regmatch_t pmatch[], regex_t *regex, const char *buffer,
            const char *filename, bool flag_wf, bool flag_n, int line_num);
void grep_line(const regmatch_t pmatch[], const char *buffer,
               const ssize_t len);
void grep_line_num(size_t line_num);
void grep_filename(const char *filename);
void printerror_s(const char *program_name, const int err_return,
                  const char *msg, bool flag_silence);

#ifdef PRINT_INSIDE
void print_grep(const struct grep_param_modes *p);
#endif

#endif /* GREP_ARGS_H */