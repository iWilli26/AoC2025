#include "../../lib/base.h"
#include "../../lib/hashtable.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  const char *value;
  int count;
} Frequency;

int main(void) {
  int num_lines = 0;
  char **lines = read_file_lines("./2026/02/input.txt", &num_lines);
  if (lines == NULL || num_lines == 0) {
    fprintf(stderr,
            "No input lines in ./2026/01/input.txt (run from AoC2025 root)\n");
    return EXIT_FAILURE;
  }

  ht_hash_table *counts = ht_new(num_lines, free);
  char *line = lines[0];
  printf("%s\n\n", line);
  int i = 0;
  while (line[i] != '\0') {
    char key[2] = {line[i], '\0'};
    int *count = ht_search(counts, key);
    if (count == NULL) {
      count = malloc(sizeof(int));
      if (count == NULL) {
        perror("malloc count");
        exit(EXIT_FAILURE);
      }
      *count = 0;
      ht_insert(counts, key, count);
    }
    (*count)++;
    i++;
  }

  for (int slot = 0; slot < counts->size; slot++) {
    ht_item *item = counts->items[slot];
    if (item != NULL && item->key != NULL) {
      printf("[%d] \"%s\" => %d\n", slot, item->key, *(int *)item->value);
    }
  }

  char *originalOrder = "roygbv";

  char *order = "rvbgyo";
  int res = 0;
  int lastPos = 0;
  for (int i = 0; i < 6; i++) {
    char key[2] = {[0] = order[i], [1] = '\0'};
    int *count = ht_search(counts, key);

    if (count != NULL) {
      res += (*count - 1) * 6;
      int curPos = (strchr(originalOrder, order[i]) - &originalOrder[0]);
      int step = (curPos - lastPos + 6) % 6;
      printf("%c: count %d, pos %d, step %d\n", order[i], *count, curPos, step);
      res += step;
      lastPos = curPos;
    }
  }

  printf("Res: %d\n", res);

  ht_del_hash_table(counts);
  free_file_lines(lines, num_lines);
  return 0;
}

// gcc -Wall -Wextra -g3 -I./lib -o ./2026/02/output/2
//   ./2026/02/2.c ./lib/base.c ./lib/hashtable.c
// ./2026/02/output/2
