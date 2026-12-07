#include <stdio.h>

#define UT_IMPLEMENTATION
#include "utils.h"

typedef enum {
  RED,
  ORANGE,
  YELLOW,
  GREEN,
  BLUE,
  VIOLET,
  END,
} Position;

ut_ll_declare(LL_Position, Position);
typedef ut_da_declare(Position) Positions;

size_t calculate_data_distance(char *data, LL_Position *ll_head)
{
  char *p = data;
  LL_Position *ll_index = ll_head;

  size_t result = 0;
  while(*p != '\n' && *p != '\0') {
    ll_index = ll_index->next;
    result++;
    switch (*p) {
      case 'r':
        while (ll_index->value != RED) {
          ll_index = ll_index->next;
          result++;
        }
        break;
      case 'o':
        while (ll_index->value != ORANGE) {
          ll_index = ll_index->next;
          result++;
        }
        break;
      case 'y':
        while (ll_index->value != YELLOW) {
          ll_index = ll_index->next;
          result++;
        }
        break;
      case 'g':
        while (ll_index->value != GREEN) {
          ll_index = ll_index->next;
          result++;
        }
        break;
      case 'b':
        while (ll_index->value != BLUE) {
          ll_index = ll_index->next;
          result++;
        }
        break;
      case 'v':
        while (ll_index->value != VIOLET) {
          ll_index = ll_index->next;
          result++;
        }
        break;
      default:
        UNREACHABLE("Switch case");
        break;
    }
    p++;
  }
  return result;
}

int main(void)
{
  const char *input = "./input";
  char *data = read_entire_file(input);

  LL_Position *ll_head = NULL;
  LL_Position *ll_tail = NULL;

  for (int i = 0; i < END; i++) {
    ut_ll_push(LL_Position, ll_head, i, ll_tail);
  }
  ll_tail->next = ll_head;

  Positions ps = {0};
  char *p = data;
  size_t data_size = 1;

  while (*p != '\n' && *p != '\0') {
    switch (*p) {
      case 'r':
        ut_da_push(&ps, END);
        break;
      case 'o':
        ut_da_push(&ps, ORANGE);
        break;
      case 'y':
        ut_da_push(&ps, YELLOW);
        break;
      case 'g':
        ut_da_push(&ps, GREEN);
        break;
      case 'b':
        ut_da_push(&ps, BLUE);
        break;
      case 'v':
        ut_da_push(&ps, VIOLET);
        break;
      default:
        UNREACHABLE("Switch case");
        break;
    }
    p++;
    data_size++;
  }

  for (size_t j = 0; j < ps.count; j++) {
    for (size_t i = 0; i < ps.count - 1; i++) {
      if (ps.items[i] < ps.items[i+1]) SWAP(Position, ps.items[i], ps.items[i+1]);
    }
  }
  char* data_rewritten = calloc(data_size, sizeof(char));
  if (!data_rewritten) {
    fprintf(stderr, "Could not allocate enough memory: %zu\n", data_size);
    return 1;
  }

  char *pr = data_rewritten;
  for (size_t i = 0; i < ps.count; i++) {
    switch (ps.items[i]) {
      case END:
        *pr = 'r';
        break;
      case ORANGE:
        *pr = 'o';
        break;
      case YELLOW:
        *pr = 'y';
        break;
      case GREEN:
        *pr = 'g';
        break;
      case BLUE:
        *pr = 'b';
        break;
      case VIOLET:
        *pr = 'v';
        break;
      default:
        UNREACHABLE("Switch case");
        break;
    }
    pr++;
  }
  *pr = '\0';

  printf("Part 1 result: %zu\n", calculate_data_distance(data, ll_head));
  printf("Part 2 result: %zu\n", calculate_data_distance(data_rewritten, ll_head));

  ut_da_free(&ps);
  free(data_rewritten);
  free(data);
  ll_tail->next = NULL;
  ut_ll_free(LL_Position, ll_head);
  return 0;
}
