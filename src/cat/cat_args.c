#include "cat_args.h"

/*
filenames_ptr - список файлов для вывода
cat_param_modes - список активированых параметров cat
*/
int main(int argc, char *argv[]) {
  if (argc == 1) return 0;
  int err_return = 0;

  struct cat_param_modes cat_param = {false};
  struct cat_param_modes *cat_param_ptr = &cat_param;

  struct arr_str filenames = {0};
  struct arr_str *filenames_ptr = &filenames;

  err_return = program_args_parce(argc, argv, filenames_ptr, cat_param_ptr);

  if (err_return == 0) {
    if (filenames_ptr->len == 0)
      printerror("cat_h", err_return = ERR_FILE_MISS, "");
    else {
      file_print(filenames_ptr, cat_param_ptr);
    }
  }
#ifdef PRINT_INSIDE
  print_cat(cat_param_ptr);
  printf("filenames_ptr:\n");
  print_arr(filenames_ptr);
#endif
  del_arr(filenames_ptr);
  return 0;
}

int program_args_parce(int argc, char *argv[], struct arr_str *filenames_ptr,
                       struct cat_param_modes *cat_param_ptr) {
  int err_return = 0;
  for (int i = 1; i < argc && err_return == 0; ++i) {
    if (strlen(argv[i]) != 0) {
      if (strlen(argv[i]) > 1 && argv[i][0] == '-')
        err_return = cat_args_parce(argv[i], cat_param_ptr);
      else
        err_return = file_check(argv[i], filenames_ptr);
    }
  }
  return err_return;
}

// идентификация аргумметнов комадной строки
int cat_args_parce(const char *arg, struct cat_param_modes *cat_param_ptr) {
  int err_return = 0;
  if (arg[1] == '-')
    err_return = arguments_gnu(&(arg[2]), cat_param_ptr);
  else
    for (size_t k = 1; k < strlen(arg) && err_return == 0; ++k) {
      if ((err_return = arguments_posix(arg[k], cat_param_ptr)) != 0)
        printerror("cat_h", err_return, arg);
    }

  return err_return;
}

int arguments_posix(const char arg_c, struct cat_param_modes *md) {
  int err_return = 0;
  switch (arg_c) {
    case 'e':
      md->e = md->v = true;
      break;
    case 'E':
      md->e = true;
      break;
    case 't':
      md->t = md->v = true;
      break;
    case 'T':
      md->t = true;
      break;
    case 'b':
      md->b = true;
      break;
    case 'n':
      md->n = true;
      break;
    case 's':
      md->s = true;
      break;
    case 'v':
      md->v = true;
      break;
    default:
      // передача в printerror не одного char, а всего аргумента (-inK например)
      err_return = ERR_ARG_WRONG;
  }
  return err_return;
}

// input: "text"
int arguments_gnu(const char *arg, struct cat_param_modes *md) {
  int err_return = 0;
  if (strlen(arg) > 0) {
    if (!strcmp(arg, "number-nonblank"))
      md->b = true;
    else if (!strcmp(arg, "number"))
      md->n = true;
    else if (!strcmp(arg, "squeeze-blank"))
      md->s = true;
    else
      printerror("cat_h", err_return = ERR_ARG_WRONG, arg);
  }
  return err_return;
}

int file_check(const char *arg, struct arr_str *filenames_ptr) {
  int err_return = 0;
  FILE *file = fopen(arg, "rb");
  if (file != NULL) {
    fclose(file);
    err_return = add_str(filenames_ptr, arg);
  } else
    printerror("cat_h", ERR_FILEOPEN, arg);
  return err_return;
}

// идентификация аргументов командной строки (разделение на параметры и файлы)
int file_print(const struct arr_str *filenames_ptr,
               struct cat_param_modes *md) {
  int err_return = 0;

  struct cat_file_args cfa;
  struct cat_file_args *cfa_ptr = &cfa;
  cfa_init(cfa_ptr);
  cfa_ptr->md = md;

  FILE *file = NULL;
  for (size_t i = 0; i < filenames_ptr->len && err_return == 0; ++i) {
    if ((file = fopen(filenames_ptr->list[i], "rb")) == NULL)
      printerror("cat_h", ERR_FILEOPEN, filenames_ptr->list[i]);
    err_return = cat_file(file, md, cfa_ptr);
    if (file != NULL) fclose(file);
  }
  return err_return;
}
void cfa_init(struct cat_file_args *cfa_ptr) {
  cfa_ptr->bytes_read = 0;
  cfa_ptr->line_count = 1;
  cfa_ptr->n_count = 1;
  cfa_ptr->md = NULL;
  cfa_ptr->start_offset = 0;
  cfa_ptr->flag_newline = cfa_ptr->flag_prev_char_n = true;
}

// основная обработка файла - чтение кусками размером BUFF_SIZE
int cat_file(FILE *file, const struct cat_param_modes *md,
             struct cat_file_args *cfa_ptr) {
  int err_return = 0;
  if (file == NULL) return 0;
  if (filesize(file) != 0) {
    size_t line_tmp = cfa_ptr->line_count;
    bool flag_newline_tmp = cfa_ptr->flag_newline;
    cfa_init(cfa_ptr);
    cfa_ptr->line_count = line_tmp;
    cfa_ptr->flag_newline = cfa_ptr->flag_prev_char_n = flag_newline_tmp;
    cfa_ptr->md = md;

    char *buffer = calloc(BUFF_SIZE, sizeof(char));
    if (buffer == NULL)
      printerror("cat_h", err_return = ERR_MEM_ALLOC, "buffer = calloc");

    while (err_return == 0 &&
           (cfa_ptr->bytes_read = fread(buffer, 1, BUFF_SIZE, file)) != 0) {
      cat_write_line(buffer, cfa_ptr);
    }
    free(buffer);
  }
  return err_return;
}

// вывод нумерации для каждой линии из файла
void cat_linenum(const struct cat_file_args *cfa_ptr, bool flag_write_newline) {
  if (flag_write_newline)
    fprintf(stdout, "%*zu\t", NUM_SPACE_LEN, cfa_ptr->line_count);
}

// вывод данных между escape последовательностями
void cat_write_buff(const char *buffer, struct cat_file_args *cfa_ptr,
                    const size_t *end_offset) {
  fwrite(&(buffer[cfa_ptr->start_offset]), 1,
         *end_offset - cfa_ptr->start_offset, stdout);

  cfa_ptr->start_offset = *end_offset + 1;
  cfa_ptr->flag_newline = false;
  cfa_ptr->n_count = 0;
  cfa_ptr->flag_prev_char_n = false;
}

// работа с escape последовательностями
void cat_esc(const char *str) { fprintf(stdout, "%s", str); }
static inline const char *cat_endline(bool flag) { return flag ? "$\n" : "\n"; }
static inline const char *cat_tab(bool v) { return v ? "^I" : "\t"; }

// вывод esc знака
void cat_esc_print(char *buffer, struct cat_file_args *cfa_ptr,
                   const size_t *i) {
  const struct cat_param_modes *md = cfa_ptr->md;
  cat_linenum(cfa_ptr, (md->n || md->b) && cfa_ptr->flag_newline);
  cat_write_buff(buffer, cfa_ptr, i);
  if (buffer[*i] < 0) {
    buffer[*i] &= 0x7F;
    fputs("M-", stdout);
  }
  if (buffer[*i] < 32) {
    putchar('^');
    putchar('@' + buffer[*i]);
  } else if (buffer[*i] < 127)
    putchar(buffer[*i]);
  else {
    putchar('^');
    putchar('?');
  }
}

void cat_write_line(char *buffer, struct cat_file_args *cfa_ptr) {
  cfa_ptr->start_offset = 0;
  for (size_t i = 0; i < cfa_ptr->bytes_read; ++i)
    find_esc(buffer, cfa_ptr, &i);
  if (cfa_ptr->bytes_read - cfa_ptr->start_offset > 0) {
    cat_linenum(cfa_ptr,
                (cfa_ptr->md->n || cfa_ptr->md->b) && cfa_ptr->flag_newline);

    cat_write_buff(buffer, cfa_ptr, &(cfa_ptr->bytes_read));
  }
}
void find_esc(char *buffer, struct cat_file_args *cfa_ptr, const size_t *i) {
  const struct cat_param_modes *md = cfa_ptr->md;
  size_t *n_count = &(cfa_ptr->n_count);
  bool *flag_prev_char_n = &(cfa_ptr->flag_prev_char_n);

  if (buffer[*i] > 31 && buffer[*i] < 127) {
    *n_count = 0;
    *flag_prev_char_n = false;
  } else if (buffer[*i] == '\n') {
    cat_newline(buffer, cfa_ptr, i);
  } else if (buffer[*i] == '\t') {
    // TODO: cat_write
    cat_linenum(cfa_ptr, (md->n || md->b) && cfa_ptr->flag_newline);
    cat_write_buff(buffer, cfa_ptr, i);
    cat_esc(cat_tab(md->t));
  } else if (md->v) {
    cat_esc_print(buffer, cfa_ptr, i);
  }
}

void cat_newline(const char *buffer, struct cat_file_args *cfa_ptr,
                 const size_t *end_offset) {
  const struct cat_param_modes *md = cfa_ptr->md;
  size_t *n_count = &(cfa_ptr->n_count);
  size_t *line_count = &(cfa_ptr->line_count);
  bool *flag_prev_char_n = &(cfa_ptr->flag_prev_char_n);
  bool *flag_newline = &(cfa_ptr->flag_newline);

  if (!*flag_prev_char_n) {
    cat_linenum(cfa_ptr, (md->n || md->b) && *flag_newline);
    cat_write_buff(buffer, cfa_ptr, end_offset);
    cat_esc(cat_endline(md->e));
    *n_count = 1;
    ++(*line_count);

  } else {
    ++(*n_count);
    if ((*n_count < 3 && md->s) || !md->s) {
      cat_linenum(cfa_ptr, md->n && !md->b);
      if (md->n && !md->b) ++(*line_count);
      cat_esc(cat_endline(md->e));
    }
    cfa_ptr->start_offset = *end_offset + 1;
  }
  *flag_prev_char_n = true;
  *flag_newline = true;
}
#ifdef PRINT_INSIDE
void print_cat(const struct cat_param_modes *cat_param_ptr) {
  printf("%d -n --number\n", cat_param_ptr->n);
  printf("%d -b --number-nonblank\n", cat_param_ptr->b);
  printf("%d -t --T\n", cat_param_ptr->t);
  printf("%d -e --E\n", cat_param_ptr->e);
  printf("%d -s --squeeze-blank\n", cat_param_ptr->s);
}
#endif
