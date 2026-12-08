#include "../../lib/base.h"
#include "../../lib/hashtable.h"
#include "../../lib/map.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINKS 4

typedef struct {
  int ids[MAX_LINKS];
  int count;
} Node;

static Node *get_links(ht_hash_table *ht, const char *node) {
  Node *links = ht_search(ht, node);
  if (links != NULL) {
    return links;
  }
  links = malloc(sizeof(Node));
  if (links == NULL) {
    perror("malloc links");
    exit(EXIT_FAILURE);
  }
  links->count = 0;
  ht_insert(ht, node, links);
  return links;
}

static void add_link(Node *links, const char *node, int id) {
  if (links->count == MAX_LINKS) {
    fprintf(stderr, "node %s has more than %d links (adding %d)\n", node,
            MAX_LINKS, id);
    exit(EXIT_FAILURE);
  }
  links->ids[links->count] = id;
  links->count++;
}

int main(void) {
  int num_lines = 0;
  char **lines = read_file_lines("./2026/06/input.txt", &num_lines);
  if (lines == NULL || num_lines == 0) {
    return EXIT_FAILURE;
  }
  ht_hash_table *ht = ht_new(num_lines, free);

  for (int i = 0; i < num_lines; i++) {
    char *node = strtok(lines[i], "-");
    if (node == NULL) {
      continue;
    }
    Node *links = get_links(ht, node);
    char *token = strtok(NULL, ",");
    while (token != NULL) {
      add_link(links, node, atoi(token));
      token = strtok(NULL, ",");
    }
  }

  for (int slot = 0; slot < ht->size; slot++) {
    ht_item *item = ht->items[slot];
    if (item == NULL || item->key == NULL) {
      continue;
    }
    Node *links = item->value;
    printf("%s ->", item->key);
    for (int l = 0; l < links->count; l++) {
      printf(" %d", links->ids[l]);
    }
    printf("\n");
  }

  ht_del_hash_table(ht);
  free_file_lines(lines, num_lines);
  return 0;
}
