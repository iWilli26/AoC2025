#include "../../lib/base.h"
#include "../../lib/hashtable.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define K 3

typedef struct {
  const char *value;
  int count;
} Frequency;

static int by_count_desc(const void *a, const void *b) {
  const Frequency *fa = a;
  const Frequency *fb = b;
  if (fa->count != fb->count) {
    return fb->count - fa->count;
  }
  return strcmp(fa->value, fb->value);
}

int main(void) {
  int num_lines = 0;
  char **lines = read_file_lines("./2026/01/input.txt", &num_lines);
  if (lines == NULL || num_lines == 0) {
    fprintf(stderr,
            "No input lines in ./2026/01/input.txt (run from AoC2025 root)\n");
    return EXIT_FAILURE;
  }

  ht_hash_table *counts = ht_new(num_lines, free);

  for (int i = 0; i < num_lines; i++) {
    int *count = ht_search(counts, lines[i]);
    if (count == NULL) {
      count = malloc(sizeof(int));
      if (count == NULL) {
        perror("malloc count");
        exit(EXIT_FAILURE);
      }
      *count = 0;
      ht_insert(counts, lines[i], count);
    }
    (*count)++;
  }

  Frequency *frequencies = malloc((size_t)counts->count * sizeof(Frequency));
  if (frequencies == NULL) {
    perror("malloc frequencies");
    return EXIT_FAILURE;
  }

  int num_distinct = 0;
  for (int i = 0; i < counts->size; i++) {
    ht_item *item = counts->items[i];
    if (item != NULL && item->key != NULL) {
      frequencies[num_distinct].value = item->key;
      frequencies[num_distinct].count = *(int *)item->value;
      num_distinct++;
    }
  }
  qsort(frequencies, (size_t)num_distinct, sizeof(Frequency), by_count_desc);

  long long res = 1;

  for (int i = 0; i < K && i < num_distinct; i++) {
    printf("%s: %d\n", frequencies[i].value, frequencies[i].count);
    res *= atoll(frequencies[i].value);
  }
  printf("Product: %lld\n", res);

  free(frequencies);
  ht_del_hash_table(counts);
  free_file_lines(lines, num_lines);
  return 0;
}

// gcc -Wall -Wextra -g3 -I./lib -o ./2026/01/output/01
//   ./2026/01/01.c ./lib/base.c ./lib/hashtable.c
// ./2026/01/output/01
