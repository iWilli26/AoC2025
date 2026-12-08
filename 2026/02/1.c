#include "../../lib/base.h"
#include "../../lib/hashtable.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define K 3

int main(void) {
  int num_lines = 0;
  char **lines = read_file_lines("./2026/02/input.txt", &num_lines);
  if (lines == NULL || num_lines == 0) {
    return EXIT_FAILURE;
  }
  char *order = "roygbv";

  char *line = lines[0];
  int i = 0;
  int sum = 0;
  while (line[i + 1] != '\0') {
    int originPos;
    int destPos;
    for (int j = 0; j < 6; j++) {
      if (order[j] == line[i]) {
        originPos = j;
      }
      if (order[j] == line[i + 1]) {
        destPos = j;
      }
    }

    int forward;
    if (destPos == originPos) {
      forward = 6;
    } else {
      forward = (destPos - originPos + 6) % 6;
    }
    printf("%c %c => %d %d => %d\n", order[originPos], order[destPos],
           originPos, destPos, forward);
    sum += forward;
    i++;
  }

  printf("%d\n", sum);

  free_file_lines(lines, num_lines);
  return 0;
}

// gcc -Wall -Wextra -g3 -I./lib -o ./2026/02/output/1
//   ./2026/02/1.c ./lib/base.c ./lib/hashtable.c
// ./2026/02/output/1
