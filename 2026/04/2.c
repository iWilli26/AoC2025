#include "../../lib/base.h"
#include "../../lib/hashtable.h"
#include "../../lib/map.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  const char *line;
  int line_length;
  int period;
  const char *diff;
} Search;

static bool column_matches(const Search *search, int column, char letter) {
  for (int i = column; i < search->line_length; i += search->period) {
    if (search->line[i] != '?' && search->line[i] != letter) {
      return false;
    }
  }
  return true;
}

static bool fill_code(const Search *search, char *code, int pos) {
  if (pos == search->period) {
    printf("  valid code \"%s\"\n", code);
    return true;
  }
  if (code[pos] != '?') {
    return column_matches(search, pos, code[pos]) &&
           fill_code(search, code, pos + 1);
  }
  for (int i = 0; search->diff[i] != '\0'; i++) {
    char letter = search->diff[i];
    if (!column_matches(search, pos, letter)) {
      continue;
    }
    code[pos] = letter;
    if (fill_code(search, code, pos + 1)) {
      return true;
    }
  }
  code[pos] = '?';
  return false;
}

bool build_code(const char *line, int line_length, int period,
                const char *diff) {
  char *code = malloc((size_t)period + 1);
  if (code == NULL) {
    perror("malloc code");
    exit(EXIT_FAILURE);
  }
  memcpy(code, line, (size_t)period);
  code[period] = '\0';

  Search search = {line, line_length, period, diff};
  bool found = fill_code(&search, code, 0);

  free(code);
  return found;
}

int process_line(char *line, char *diff, int num_diff) {
  if (num_diff == 0) {
    return 1;
  }

  int line_length = (int)strlen(line);
  for (int period = num_diff; period <= line_length; period++) {
    if (build_code(line, line_length, period, diff)) {
      return period;
    }
  }
  return line_length;
}

int collect_distinct(const char *line, char *diff) {
  int num_diff = 0;
  diff[0] = '\0';
  for (int i = 0; line[i] != '\0'; i++) {
    char c = line[i];
    if (c != '?' && strchr(diff, c) == NULL) {
      diff[num_diff] = c;
      num_diff++;
      diff[num_diff] = '\0';
    }
  }
  return num_diff;
}

int main(void) {
  int num_lines = 0;
  char **lines = read_file_lines("./2026/04/input.txt", &num_lines);
  if (lines == NULL || num_lines == 0) {
    return EXIT_FAILURE;
  }

  int res = 0;
  size_t total_length = 0;
  for (int i = 0; i < num_lines; i++) {
    total_length += strlen(lines[i]);
  }
  char *newLine = malloc(total_length + 1);
  if (newLine == NULL) {
    perror("malloc newLine");
    return EXIT_FAILURE;
  }
  size_t offset = 0;
  for (int i = 0; i < num_lines; i++) {
    size_t length = strlen(lines[i]);
    memcpy(newLine + offset, lines[i], length);
    offset += length;
  }
  newLine[total_length] = '\0';

  char *diff = malloc(strlen(newLine) + 1);
  if (diff == NULL) {
    perror("malloc diff");
    return EXIT_FAILURE;
  }
  int num_diff = collect_distinct(newLine, diff);
  printf("%s => \"%s\" (%d)\n", newLine, diff, num_diff);

  int min_period = process_line(newLine, diff, num_diff);
  res += min_period;
  printf("  => minimum period %d\n", min_period);

  free(diff);
  free(newLine);

  printf("final res %d\n", res);
  free_file_lines(lines, num_lines);
  return 0;
}

// gcc -Wall -Wextra -g3 -I./lib -o ./2026/04/output/2 ./2026/04/2.c
// ./lib/base.c ./lib/hashtable.c
// ./2026/04/output/2
