#include <stdio.h>
#include <limits.h>

#define UT_IMPLEMENTATION
#include "utils.h"

typedef struct {
  int k;
  int v;
} KV;

typedef ut_da_declare(KV) Dict;

int main(void)
{
  // const char* input = "src/day1/input";
  const char* input = "./input";
  char* data = read_entire_file(input);

  Dict ids = {0};

  char* line = strtok(data, "\n");
  while (line) {
    int key = atoi(line);
    if (key == 0) {
      fprintf(stderr, "Failed to convert %s\n", line);
      break;
    }

    bool found = false;
    for (size_t i = 0; i < ids.count; i++) {
      if (ids.items[i].k == key) {
        found = true;
        ids.items[i].v++;
        break;
      }
    }
    if (!found) {
      KV kv = {
        .k = key,
        .v = 1
      };
      ut_da_push(&ids, kv);
    }
    line = strtok(NULL, "\n");
  }

  printf("\nTop 3 keys:\n");
  size_t result = 1;
  for (int k = 0; k < 3; k++) {
    int max_v = 0;
    size_t index = 0;
    for (size_t i = 0; i < ids.count; i++) {
      int v = ids.items[i].v;
      if (max_v < v) {
        max_v = v;
        index = i;
      }
    }
    result *= ids.items[index].k;
    printf("%d: %d\n", ids.items[index].k, ids.items[index].v);
    ut_da_remove(&ids, index);
  }
  printf("result: %zu\n", result);

  printf("\nLast 3 keys:\n");
  result = 1;
  for (int k = 0; k < 3; k++) {
    int min_v = INT_MAX;
    size_t index = 0;
    for (size_t i = 0; i < ids.count; i++) {
      int v = ids.items[i].v;
      if (min_v > v) {
        min_v = v;
        index = i;
      }
    }
    result *= ids.items[index].k;
    printf("%d: %d\n", ids.items[index].k, ids.items[index].v);
    ut_da_remove(&ids, index);
  }
  printf("result: %zu\n", result);

  free(data);
  ut_da_free(&ids);
  return 0;
}
