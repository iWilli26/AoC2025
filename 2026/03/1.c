#include "../../lib/base.h"
#include "../../lib/hashtable.h"
#include "../../lib/map.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define K 3

PointChar *findAllChar(MapChar *map, int *count, char C) {
  PointChar *found = malloc(map->width * map->height * sizeof(PointChar));
  for (int i = 0; i < map->width; i++) {
    for (int j = 0; j < map->height; j++) {
      if (map->points[j][i].value == C) {
        found[*count] = map->points[j][i];
        (*count)++;
      }
    }
  }
  return found;
}

bool isSquare(MapChar *map, PointChar origin, int size) {
  if (map->points[origin.y][origin.x + size].value == '#' &&
      map->points[origin.y + size][origin.x].value == '#' &&
      map->points[origin.y + size][origin.x + size].value == '#') {
    return true;
  }
  return false;
}

int numSquares(MapChar *map, PointChar origin) {
  long long maxRight = map->width - 1 - origin.x;
  long long maxDown = map->height - 1 - origin.y;
  long long maxSize = maxRight < maxDown ? maxRight : maxDown;

  int count = 0;
  for (int i = 1; i <= maxSize; i++) {
    if (isSquare(map, origin, i)) {
      count++;
    }
  }
  return count;
}

int main(void) {
  MapChar *map = create_map_char(("./2026/03/input.txt"));
  print_map_char(map);
  int count = 0;

  PointChar *found = findAllChar(map, &count, '#');

  int res = 0;

  for (int i = 0; i < count; i++) {
    int numberOfSquare = numSquares(map, found[i]);
    if (numberOfSquare > 0) {
      printf("found %d square(s)\n\n", numberOfSquare);
    }
    res += numberOfSquare;
  }
  printf("Final res %d\n", res);
  free(found);
  free_map_char(map);
  return 0;
}

// gcc -Wall -Wextra -g3 -I./lib -o ./2026/03/output/1
//   ./2026/03/1.c ./lib/base.c ./lib/map.c
// ./2026/03/output/1
