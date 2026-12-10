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
  int x;
  int y;
  int distance;
  int first_distance;
} Node;

void print_ht(ht_hash_table *ht) {
  for (int slot = 0; slot < ht->size; slot++) {
    ht_item *item = ht->items[slot];
    if (item == NULL || item->key == NULL) {
      continue;
    }
    Node *links = item->value;
    printf("%s -> (%d, %d)", item->key, links->x, links->y);
    printf("\n");
  }
}

static Node *get_node(ht_hash_table *ht, const char *node) {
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
  links->distance = -1;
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

static Node *find_node(ht_hash_table *ht, int id) {
  char key[12];
  snprintf(key, sizeof(key), "%d", id);
  return ht_search(ht, key);
}

void bfs(ht_hash_table *ht, int start) {
  for (int slot = 0; slot < ht->size; slot++) {
    ht_item *item = ht->items[slot];
    if (item == NULL || item->key == NULL) {
      continue;
    }
    Node *node = item->value;
    node->distance = -1;
  }

  int *queue = malloc((size_t)ht->count * sizeof(int));
  if (queue == NULL) {
    perror("malloc queue");
    exit(EXIT_FAILURE);
  }
  int head = 0;
  int tail = 0;

  find_node(ht, start)->distance = 0;
  queue[tail] = start;
  tail++;

  while (head < tail) {
    int id = queue[head];
    head++;
    Node *node = find_node(ht, id);

    for (int i = 0; i < node->count; i++) {
      int link = node->ids[i];
      Node *tail_node = find_node(ht, link);
      if (tail_node->distance != -1) {
        continue;
      }
      tail_node->distance = node->distance + 1;
      queue[tail] = link;
      tail++;
    }
  }

  free(queue);
}

static void save_first_distance(ht_hash_table *ht) {
  for (int slot = 0; slot < ht->size; slot++) {
    ht_item *item = ht->items[slot];
    if (item == NULL || item->key == NULL) {
      continue;
    }
    Node *node = item->value;
    node->first_distance = node->distance;
  }
}

static int closest_corner(ht_hash_table *ht, const int *corners) {
  int closest = corners[1];
  for (int c = 2; c < 4; c++) {
    if (find_node(ht, corners[c])->distance <
        find_node(ht, closest)->distance) {
      closest = corners[c];
    }
  }
  return closest;
}

static void set_coordinates(ht_hash_table *ht, int width) {
  for (int slot = 0; slot < ht->size; slot++) {
    ht_item *item = ht->items[slot];
    if (item == NULL || item->key == NULL) {
      continue;
    }
    Node *node = item->value;
    node->x = (node->first_distance - node->distance + width) / 2;
    node->y = (node->first_distance + node->distance - width) / 2;
  }
}

static void rotate_coord(ht_hash_table *ht, int width) {
  for (int slot = 0; slot < ht->size; slot++) {
    ht_item *item = ht->items[slot];
    if (item == NULL || item->key == NULL) {
      continue;
    }
    Node *node = item->value;
    int old_x = node->x;
    node->x = width - node->y;
    node->y = old_x;
  }
}

static void flip_coord(ht_hash_table *ht, int width) {
  for (int slot = 0; slot < ht->size; slot++) {
    ht_item *item = ht->items[slot];
    if (item == NULL || item->key == NULL) {
      continue;
    }
    Node *node = item->value;
    node->x = width - node->x;
  }
}

int main(void) {
  int num_lines = 0;

  char **lines = read_file_lines("./2026/06/input.txt", &num_lines);
  if (lines == NULL || num_lines == 0) {
    return EXIT_FAILURE;
  }
  ht_hash_table *ht = ht_new(num_lines, free);

  for (int i = 0; i < num_lines; i++) {
    char *nodeId = strtok(lines[i], "-");
    if (nodeId == NULL) {
      continue;
    }
    Node *links = get_node(ht, nodeId);
    char *token = strtok(NULL, ",");
    while (token != NULL) {
      add_link(links, nodeId, atoi(token));

      Node *foundNode = get_node(ht, token);
      if (foundNode != NULL) {
        add_link(foundNode, token, atoi(nodeId));
      }
      token = strtok(NULL, ",");
    }
  }

  int corners[4] = {};
  int counter = 0;
  for (int slot = 0; slot < ht->size; slot++) {
    ht_item *item = ht->items[slot];
    if (item == NULL || item->key == NULL) {
      continue;
    }
    Node *node = item->value;
    if (node->count != 2) {
      continue;
    }
    if (counter == 4) {
      fprintf(stderr, "more than 4 corners (nodes with 2 links)\n");
      exit(EXIT_FAILURE);
    }
    corners[counter] = atoi(item->key);
    counter++;
  }

  if (counter != 4) {
    fprintf(stderr, "expected 4 corners, found %d\n", counter);
    exit(EXIT_FAILURE);
  }

  bfs(ht, corners[0]);
  save_first_distance(ht);
  int second = closest_corner(ht, corners);
  int width = find_node(ht, second)->distance;
  bfs(ht, second);
  set_coordinates(ht, width);

  Node *one = find_node(ht, 1);
  Node *two = find_node(ht, 2);
  Node *three = find_node(ht, 3);
  Node *target = find_node(ht, 2026);
  if (one == NULL || two == NULL || three == NULL || target == NULL) {
    fprintf(stderr, "node 1, 2, 3 or 2026 is missing from the input\n");
    exit(EXIT_FAILURE);
  }

  bool found = false;
  for (int i = 0; i < 8; i++) {
    if (i == 4) {
      flip_coord(ht, width);
    }
    int dx = 47 - one->x;
    int dy = 30 - one->y;
    if (two->x + dx == 29 && two->y + dy == 59 && three->x + dx == 56 &&
        three->y + dy == 35) {
      printf("(%d,%d)\n", target->x + dx, target->y + dy);
      found = true;
      break;
    }
    rotate_coord(ht, width);
  }
  if (!found) {
    fprintf(stderr, "no rotation or flip matches the known points\n");
    exit(EXIT_FAILURE);
  }

  ht_del_hash_table(ht);
  free_file_lines(lines, num_lines);
  return 0;
}
