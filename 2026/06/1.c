#include "../../lib/base.h"
#include "../../lib/hashtable.h"
#include "../../lib/map.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
  int num_lines = 0;
  char **lines = read_file_lines("./2026/06/input.txt", &num_lines);
  if (lines == NULL || num_lines == 0) {
    return EXIT_FAILURE;
  }
  ht_hash_table *ht = ht_new(num_lines, free);

  for (int i = 0; i < num_lines; i++) {
    int *count = ht_search(ht, lines[i]);
    if (count == NULL) {
      count = malloc(sizeof(int));
      if (count == NULL) {
        perror("malloc count");
        exit(EXIT_FAILURE);
      }
      *count = 0;
      ht_insert(ht, lines[i], count);
    }
    (*count)++;
  }

  ht_del_hash_table(ht);
  free_file_lines(lines, num_lines);
  return 0;
}
