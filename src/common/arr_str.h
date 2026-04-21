#ifndef ARR_STR_H
#define ARR_STR_H

#include <stdio.h>

#include "common.h"

struct arr_str {
  size_t len;
  char **list;
};

void init_arr(struct arr_str *arr);
int add_str(struct arr_str *arr, const char *str);
void del_arr(struct arr_str *arr);

#ifdef PRINT_INSIDE
void print_arr(const struct arr_str *arr);
#endif

#endif /* ARR_STR_H */