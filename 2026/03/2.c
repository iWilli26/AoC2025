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

bool isDieseAt(MapChar *map, long long x, long long y) {
  bool insideGrid = x >= 0 && x < map->width && y >= 0 && y < map->height;
  return insideGrid && map->points[y][x].value == '#';
}

bool isSquare(MapChar *map, PointChar origin, int dx, int dy) {
  long long aX = origin.x;
  long long aY = origin.y;

  long long bX = aX + dx;
  long long bY = aY + dy;

  long long cX = bX - dy;
  long long cY = bY + dx;

  long long dX = aX - dy;
  long long dY = aY + dx;

  return isDieseAt(map, bX, bY) && isDieseAt(map, cX, cY) &&
         isDieseAt(map, dX, dY);
}

int numSquares(MapChar *map, PointChar origin, PointChar *found,
               int countFound) {

  int count = 0;
  for (int i = 0; i < countFound; i++) {
    int dx = found[i].x - origin.x;
    int dy = found[i].y - origin.y;
    if (dx >= 1 && dy >= 0) {
      if (isSquare(map, origin, dx, dy)) {
        count++;
      }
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
    int numberOfSquare = numSquares(map, found[i], found, count);
    if (numberOfSquare > 0) {
      printf("position (%lld, %lld) found %d square(s)\n", found[i].x,
             found[i].y, numberOfSquare);
    }
    res += numberOfSquare;
  }
  printf("\n\nFinal res %d\n", res);
  free(found);
  free_map_char(map);
  return 0;
}

// gcc -Wall -Wextra -g3 -I./lib -o ./2026/03/output/2
//   ./2026/03/2.c ./lib/base.c ./lib/map.c
// ./2026/03/output/2
