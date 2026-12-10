#include "../../lib/base.h"
#include "../../lib/hashtable.h"
#include "../../lib/map.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_SIZE 16

typedef enum { POINT_AT, POINT_FROM, POINT_BETWEEN } PointKind;

typedef struct {
  int x;
  int y;
} Coord;

typedef struct {
  PointKind kind;
  int x;
  int y;
  int dx;
  int dy;
  char origin[NAME_SIZE];
  char first[NAME_SIZE];
  char second[NAME_SIZE];
} Point;

void print_ht(ht_hash_table *ht) {
  for (int slot = 0; slot < ht->size; slot++) {
    ht_item *item = ht->items[slot];
    if (item == NULL || item->key == NULL) {
      continue;
    }
    Point *point = item->value;
    if (point->kind == POINT_AT) {
      printf("%s at (%d, %d)\n", item->key, point->x, point->y);
    } else if (point->kind == POINT_FROM) {
      printf("%s is (%d, %d) from %s\n", item->key, point->dx, point->dy,
             point->origin);
    } else {
      printf("%s is between %s and %s\n", item->key, point->first,
             point->second);
    }
  }
}

static Point *get_point(ht_hash_table *ht, const char *name) {
  Point *point = ht_search(ht, name);
  if (point != NULL) {
    return point;
  }
  point = calloc(1, sizeof(Point));
  if (point == NULL) {
    perror("calloc point");
    exit(EXIT_FAILURE);
  }
  ht_insert(ht, name, point);
  return point;
}

static void parse_line(ht_hash_table *ht, const char *line, int line_number) {
  char name[NAME_SIZE];
  char first[NAME_SIZE];
  char second[NAME_SIZE];
  int x;
  int y;

  if (sscanf(line, "%15s is at %d,%d", name, &x, &y) == 3) {
    Point *point = get_point(ht, name);
    point->kind = POINT_AT;
    point->x = x;
    point->y = y;
  } else if (sscanf(line, "%15s is %d,%d from %15s", name, &x, &y, first) ==
             4) {
    Point *point = get_point(ht, name);
    point->kind = POINT_FROM;
    point->dx = x;
    point->dy = y;
    strcpy(point->origin, first);
  } else if (sscanf(line, "%15s is between %15s and %15s", name, first,
                    second) == 3) {
    Point *point = get_point(ht, name);
    point->kind = POINT_BETWEEN;
    strcpy(point->first, first);
    strcpy(point->second, second);
  } else {
    fprintf(stderr, "cannot parse line %d: %s\n", line_number, line);
    exit(EXIT_FAILURE);
  }
}

static Coord get_coord(ht_hash_table *ht, char *key) {
  Point *point = get_point(ht, key);
  if (point->kind == POINT_AT) {
    Coord res = {point->x, point->y};
    return res;
  } else if (point->kind == POINT_FROM) {
    Point *origin = get_point(ht, point->origin);
    Coord origin_coord = get_coord(ht, point->origin);
    Coord res = {origin_coord.x + point->dx, origin_coord.y + point->dy};
    origin->kind = POINT_AT;
    origin->x = origin_coord.x;
    origin->y = origin_coord.y;
    return res;
  } else {
    Point *first = get_point(ht, point->first);
    Point *second = get_point(ht, point->second);
    Coord first_coord = get_coord(ht, point->first);
    Coord second_coord = get_coord(ht, point->second);
    Coord res = {(first_coord.x + second_coord.x) / 2,
                 (first_coord.y + second_coord.y) / 2};
    first->kind = POINT_AT;
    first->x = first_coord.x;
    first->y = first_coord.y;

    second->kind = POINT_AT;
    second->x = second_coord.x;
    second->y = second_coord.y;

    return res;
  }
}

int main(void) {
  int num_lines = 0;
  char **lines = read_file_lines("./2026/07/input.txt", &num_lines);
  if (lines == NULL || num_lines == 0) {
    return EXIT_FAILURE;
  }
  ht_hash_table *ht = ht_new(num_lines, free);

  for (int i = 0; i < num_lines; i++) {
    parse_line(ht, lines[i], i + 1);
  }

  print_ht(ht);
  Coord res = get_coord(ht, "SHOVEL");
  printf("%d, %d\n", res.x, res.y);
  ht_del_hash_table(ht);
  free_file_lines(lines, num_lines);
  return 0;
}
