#define _GNU_SOURCE
#include "grep_args.h"

#include <regex.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../common/arr_str.h"
#include "../common/common.h"

// оформление вывода данных
// static inline void print_red_bold(void) { printf("\033[1;31m"); }
// static inline void print_green(void) { printf("\033[32m"); }
// static inline void print_magenta(void) { printf("\033[35m"); }
// static inline void print_reset(void) { printf("\033[0m"); }
// static inline void print_dots(void) { printf("\033[36m:\033[0m"); }
// зачем (void)

static inline int print_red_bold() { return 0; }
static inline int print_green() { return 0; }
static inline int print_magenta() { return 0; }
static inline int print_reset() { return 0; }
static inline int print_dots() {
  printf(":");
  return 0;
}

int main(int argc, char *argv[]) {
  int err_return = 0;

  struct grep_param_modes md_stat = {false};
  struct grep_param_modes *md = &md_stat;

  struct arr_str pattern = {0};
  struct arr_str filenames = {0};

  struct arr_str *pattern_ptr = &pattern;  // массив паттернов (строк)
  struct arr_str *filenames_ptr =
      &filenames;  // массив имен файлов для поиска (строк)

  err_return = grep_args(argc, argv, md, pattern_ptr, filenames_ptr);
  if (err_return == 0) err_return = grep_md_modify(md, filenames_ptr->len);

  if (err_return == 0) {
    size_t reg_len = pattern_ptr->len;
    regex_t *regex_arr = malloc(sizeof(regex_t) * reg_len);
    int cflags = REG_NEWLINE;
    cflags = md->e ? cflags | REG_EXTENDED : cflags;
    cflags = md->i ? cflags | REG_ICASE : cflags;

    for (size_t p = 0; p < reg_len && err_return == 0; ++p) {
      int rc = regcomp(&(regex_arr[p]), pattern_ptr->list[p], cflags);
      if (rc != 0) {
        reg_error_s(&(regex_arr[p]), rc, pattern_ptr->list[p],
                    err_return = ERR_PAT_COMPILE, md->s);
        for (size_t i = 0; i < p; ++i) regfree(&(regex_arr[i]));
      }
      // else
      //     printf("pat comp [%s]\n", pattern_ptr->list[p]);
    }
    if (err_return == 0) {
      FILE *file = NULL;
      for (size_t i = 0; i < filenames_ptr->len; ++i) {
        if ((file = fopen(filenames_ptr->list[i], "r")) == NULL)
          printerror_s("grep_h", ERR_FILEOPEN, filenames_ptr->list[i], md->s);
        grep_file(reg_len, file, filenames_ptr->list[i], regex_arr, md);
        if (file != NULL) fclose(file);
      }

      for (size_t p = 0; p < reg_len; ++p) {
        regfree(&(regex_arr[p]));
      }
    }
    free(regex_arr);
  }

#ifdef PRINT_INSIDE
  print_grep(md);
  printf("pattern_ptr:\n");
  print_arr(pattern_ptr);
  printf("filenames_ptr:\n");
  print_arr(filenames_ptr);
#endif

  del_arr(filenames_ptr);
  del_arr(pattern_ptr);
  return 0;
}

// валидация аргументов
int grep_args(int argc, char *argv[], struct grep_param_modes *md,
              struct arr_str *pattern_ptr, struct arr_str *filenames_ptr) {
  int err_return = 0;

  bool pattern_found = false;  // первый аргумент (не параметр) идет в список
                               // паттернов если отсутствуют флаги -e -f
  int *gm_arr = NULL;  // массив соответствий аргумент {параметр {обычный, -e,
                       // -f}, паттерн, файл чтения, файл параметров}
  int gm = GREP_MODE;
  if ((gm_arr = calloc(argc, sizeof(int))) == NULL)
    printerror_s("grep_h", err_return = ERR_MEM_ALLOC, "gm_arr = calloc",
                 md->s);
  else
    gm_arr[0] = GREP_MODE;
  for (int i = 1; i < argc && err_return == 0;
       ++i) {  // идентификация аргументов командной строки
    // если предыдущий аргумент был -e - получим паттерн с первым символом '-'
    if (strlen(argv[i]) > 1 && gm != GREP_E_MODE && gm != GREP_F_MODE &&
        argv[i][0] == '-') {
      gm = GREP_MODE;
      for (size_t k = 1;
           k < strlen(argv[i]) && err_return == 0 && gm == GREP_MODE; ++k) {
        gm = grep_arguments_posix(argv[i][k], md);
        if (gm == GREP_ERR)
          printerror_s("grep_h", err_return = ERR_ARG_WRONG, argv[i], 0);
        if (gm == GREP_E_MODE) {
          pattern_found = true;
        }
        if (gm == GREP_F_MODE) {
          err_return = file_check(&(argv[i][k + 1]), pattern_ptr, filenames_ptr,
                                  GREP_F_MODE, &pattern_found, md->s);
          pattern_found = true;
        }
      }
      gm_arr[i] = gm;
    } else {
      gm = gm_arr[i] = GREP_FILE;
    }
  }
  if (err_return == 0) {
    for (int i = 1; i < argc; ++i) {
      if (gm_arr[i] == GREP_FILE) {
        if ((gm_arr[i - 1] == GREP_MODE && !pattern_found) ||
            gm_arr[i - 1] == GREP_E_MODE) {
          add_str(pattern_ptr, argv[i]);
          pattern_found = true;
        } else {
          file_check(argv[i], pattern_ptr, filenames_ptr, gm_arr[i - 1],
                     &pattern_found, md->s);
        }
      }
    }
  }
  free(gm_arr);
  return err_return;
}

int grep_arguments_posix(char arg, struct grep_param_modes *md) {
  // input char
  int grep_mode = GREP_MODE;
  switch (arg) {
    case 'e': {
      md->e = true;
      grep_mode = GREP_E_MODE;
    } break;
    case 'i':
      md->i = true;
      break;
    case 'c':
      md->c = true;
      break;
    case 'l':
      md->l = true;
      break;
    case 'o':
      md->o = true;
      break;
    case 'h':
      md->h = true;
      break;
    case 'n':
      md->n = true;
      break;
    case 's':
      md->s = true;
      break;
    case 'f': {
      md->f = true;
      grep_mode = GREP_F_MODE;
    } break;
    case 'v':
      md->v = true;
      break;
    default:
      // передача в printerror не одного char, а всего аргумента (-inK например)
      grep_mode = GREP_ERR;
  }
  return grep_mode;
}

// оформление вывода
void grep_filename(const char *filename) {
  print_magenta();
  fprintf(stdout, "%s", filename);
  print_reset();
}
void grep_line_num(size_t line_num) {
  print_green();
  fprintf(stdout, "%zu", line_num);
  print_dots();
}
void grep_line(const regmatch_t pmatch[], const char *buffer,
               const ssize_t len) {
  fprintf(stdout, "%.*s", (int)pmatch[0].rm_so, buffer);
  print_red_bold();
  fprintf(stdout, "%.*s", (int)(pmatch[0].rm_eo - pmatch[0].rm_so),
          buffer + pmatch[0].rm_so);
  print_reset();
  fprintf(stdout, "%s", buffer + pmatch[0].rm_eo);
  if (buffer[len - 1] != '\n') fprintf(stdout, "\n");
}
void grep_preview(bool flag_write_filename, const char *filename, bool flag_n,
                  int line_num) {
  if (flag_write_filename) {
    grep_filename(filename);
    print_dots();
  }
  if (flag_n) grep_line_num(line_num);
}

// основная функция
int grep_file(size_t reg_len, FILE *file, const char *filename,
              regex_t *regex_arr, struct grep_param_modes *md) {
  if (file == NULL) return 0;
  if (filesize(file) == 0) return 0;

  // buffer for getline
  char *buffer = NULL;
  ssize_t len = 0;
  size_t buffer_size = 0;

  regmatch_t pmatch[1];
  int rc = 0;
  // -c args
  size_t line_count = 0;
  size_t line_num = 0;

  //-l arg
  bool flag_stop = false;

  //-v arg
  bool flag_activate = false;

  bool flag_write_filename = !md->h && md->multifile_mode;

  // start reading until the end or -l find pattern or error
  while ((len = getline(&buffer, &buffer_size, file)) != -1 && !flag_stop &&
         rc == 0) {
    ++line_num;

    //-c argument
    bool flag_stop_pattern = false;

    // остановка поиска при первом нахождении совпадения
    for (size_t r = 0; r < reg_len && !flag_stop && !flag_stop_pattern; ++r) {
      bool flag_we_found_pattern =
          regexec(&(regex_arr[r]), buffer, 1, pmatch, 0) == 0 ? true : false;

      // инверсия работы программы параметром -v
      flag_activate = (flag_we_found_pattern && !md->v) ||
                      (!flag_we_found_pattern && md->v);

      if (md->l && flag_we_found_pattern && !md->v)
        flag_stop = true;
      else if (md->c && flag_we_found_pattern) {
        ++line_count;
        flag_stop_pattern = true;
      } else if (md->o && flag_we_found_pattern &&
                 pmatch[0].rm_eo - pmatch[0].rm_so !=
                     0)  // ERR: как исправить костыль rm_eo - rm_so - вывод
                         // "пустоты"
        grep_o(pmatch, &(regex_arr[r]), buffer, filename, flag_write_filename,
               md->n, line_num);
      else if (md->v && flag_we_found_pattern) {
        flag_activate = false;
        pmatch[0].rm_so = 0;
        pmatch[0].rm_eo = 0;
        flag_stop_pattern = true;
      } else if (!md->v && flag_we_found_pattern)
        flag_stop_pattern = true;
    }
    if (md->line_mode && flag_activate) {
      grep_preview(flag_write_filename, filename, md->n, line_num);
      grep_line(pmatch, buffer, len);
    }
  }

  if (md->l && flag_activate) {
    grep_filename(filename);
    fprintf(stdout, "\n");
  }

  if (md->c && !md->l) {
    grep_preview(flag_write_filename, filename, false, 0);
    fprintf(stdout, "%zu\n", md->v ? line_num - line_count : line_count);
  }
  if (buffer != NULL) free(buffer);
  return 0;
}

void grep_o(regmatch_t pmatch[], regex_t *regex, const char *buffer,
            const char *filename, bool flag_wf, bool flag_n, int line_num) {
  const char *tmp_buf = buffer;
  do {
    grep_preview(flag_wf, filename, flag_n, line_num);
    print_red_bold();
    fprintf(stdout, "%.*s\n", (int)(pmatch[0].rm_eo - pmatch[0].rm_so),
            tmp_buf + pmatch[0].rm_so);
    print_reset();
    tmp_buf += pmatch[0].rm_eo;
  } while (regexec(regex, tmp_buf, 1, pmatch, 0) == 0 &&
           pmatch[0].rm_eo - pmatch[0].rm_so != 0);
  // TODO: ПРОВЕРИТЬ pmatch[0].rm_eo != 0 это вообще законно?
}

void reg_error_s(regex_t *regex, int rc, const char *pattern, int err_return,
                 bool flag_s) {
  char buf[128];
  regerror(rc, regex, buf, sizeof buf);
  printerror_s("grep_h", err_return, pattern, flag_s);
  if (!flag_s) fprintf(stdout, "regcomp: [%s]\n", buf);
}

int pattern_file(FILE *file, struct arr_str *patterns_ptr) {
  size_t len = 0;
  int err_return = 0;
  char *line = NULL;
  if (filesize(file) != 0) {
    ssize_t nread;
    while ((nread = getline(&line, &len, file)) != -1) {
      if (nread > 0 && line[nread - 1] == '\n') line[nread - 1] = '\0';
      if (strlen(line)) err_return = add_str(patterns_ptr, line);
    }
  }
  if (line != NULL) free(line);
  return err_return;
}

int file_check(const char *filename, struct arr_str *pattern_ptr,
               struct arr_str *filenames_ptr, int gm, bool *pattern_found,
               bool flag_s) {
  if ((filename != NULL && filename[0] == '\0') || filename == NULL) return 0;
  int err_return = 0;
  FILE *file = fopen(filename, "rb");
  if (file == NULL)
    printerror_s("grep_h", err_return = ERR_FILEOPEN, filename, flag_s);
  else {
    if (gm == GREP_F_MODE) {
      pattern_file(file, pattern_ptr);
      *pattern_found = true;
    } else
      add_str(filenames_ptr, filename);
    fclose(file);
  }
  return err_return;
}

// после чтения всех параметров выставление приоритетов работы -l -> -o -> -c ->
// simple mode (line output)
int grep_md_modify(struct grep_param_modes *md, int filenames_ptr_len) {
  int err_return = 0;
  if (filenames_ptr_len > 1) md->multifile_mode = true;

  // md->l = md->l;
  // md->o = !md->l && md->o;
  // md->c = !md->l && !md->o && md->c;
  // ERR: ИСПРАВЛЕНА ПРИОРИТЕЗАЦИЯ

  md->c = !md->l && md->c;
  md->o = !md->l && !md->c && md->o;
  md->line_mode = !md->l && !md->o && !md->c;

  if (md->v && md->o) {
    err_return = -1;
  }
  return err_return;
}

#ifdef PRINT_INSIDE
void print_grep(const struct grep_param_modes *p) {
  printf(
      "e=%d i=%d c=%d l=%d o=%d h=%d n=%d s=%d f=%d v=%d multifile_mode=%d\n",
      p->e, p->i, p->c, p->l, p->o, p->h, p->n, p->s, p->f, p->v,
      p->multifile_mode);
}
#endif

void printerror_s(const char *program_name, const int err_return,
                  const char *msg, bool flag_silence) {
  if (!flag_silence) printerror(program_name, err_return, msg);
}