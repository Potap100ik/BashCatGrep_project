#include "arr_str.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common.h"

void init_arr(struct arr_str *arr) {
  arr->list = NULL;
  arr->len = 0;
}

int add_str(struct arr_str *arr, const char *str) {
  int err_return = 0;
  arr->len += 1;
  if ((arr->list = realloc(arr->list, arr->len * sizeof(char *))) == NULL)
    printerror("arr_str", err_return = ERR_MEM_ALLOC, "arr->list = realloc");
  //
  else {
    if ((arr->list[arr->len - 1] = malloc((strlen(str) + 1) * sizeof(char))) ==
        NULL)
      printerror("arr_str", err_return = ERR_MEM_ALLOC, "arr->list = malloc");
    else
      strcpy(arr->list[arr->len - 1], str);
  }
  return err_return;
}
void del_arr(struct arr_str *arr) {
  if (arr->list != NULL) {
    for (size_t i = 0; i < arr->len; ++i) free(arr->list[i]);
    free(arr->list);
    init_arr(arr);
  }
}

#ifdef PRINT_INSIDE  // common.h
void print_arr(const struct arr_str *arr) {
  if (arr == NULL) {
    printf("arr = NULL");
  } else {
    printf("len = %zu\n", arr->len);
    for (size_t i = 0; i < arr->len; ++i) {
      printf("%zu)[%s]\n", i + 1, arr->list[i]);
    }
  }
}
#endif