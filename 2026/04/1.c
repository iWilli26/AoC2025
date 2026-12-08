#include "../../lib/base.h"
#include "../../lib/hashtable.h"
#include "../../lib/map.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool contains_all(const char *code, const char *diff) {
  for (int i = 0; diff[i] != '\0'; i++) {
    if (strchr(code, diff[i]) == NULL) {
      return false;
    }
  }
  return true;
}

void build_final_code(const char *code, size_t length, char *final_code) {
  size_t code_length = strlen(code);
  if (code_length == 0) {
    final_code[0] = '\0';
    return;
  }
  for (size_t i = 0; i < length; i++) {
    final_code[i] = code[i % code_length];
  }
  final_code[length] = '\0';
}

bool check_code(const char *line, const char *final_code) {
  for (int i = 0; line[i] != '\0'; i++) {
    if (line[i] != '?' && line[i] != final_code[i]) {
      return false;
    }
  }
  return true;
}

static bool fill_code(char *code, int pos, const char *line, const char *diff,
                      char *final_code) {
  if (code[pos] == '\0') {
    if (!contains_all(code, diff)) {
      return false;
    }
    build_final_code(code, strlen(line), final_code);
    if (!check_code(line, final_code)) {
      return false;
    }
    printf("  valid code \"%s\" => \"%s\"\n", code, final_code);
    return true;
  }
  if (code[pos] != '?') {
    return fill_code(code, pos + 1, line, diff, final_code);
  }
  bool found = false;
  for (int i = 0; diff[i] != '\0' && !found; i++) {
    code[pos] = diff[i];
    found = fill_code(code, pos + 1, line, diff, final_code);
  }
  code[pos] = '?';
  return found;
}

bool build_code(char *line, int period, char *diff, char *final_code) {
  char *code = malloc((size_t)period + 1);
  if (code == NULL) {
    perror("malloc code");
    exit(EXIT_FAILURE);
  }
  memcpy(code, line, (size_t)period);
  code[period] = '\0';

  bool found = fill_code(code, 0, line, diff, final_code);

  free(code);
  return found;
}

int process_line(char *line, char *diff, int num_diff) {
  if (num_diff == 0) {
    return 1;
  }

  size_t line_length = strlen(line);
  char *final_code = malloc(line_length + 1);
  if (final_code == NULL) {
    perror("malloc final_code");
    exit(EXIT_FAILURE);
  }

  int min_period = (int)line_length;
  for (int period = num_diff; period <= (int)line_length; period++) {
    if (build_code(line, period, diff, final_code)) {
      min_period = period;
      break;
    }
  }

  free(final_code);
  return min_period;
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

  for (int i = 0; i < num_lines; i++) {
    char *diff = malloc(strlen(lines[i]) + 1);
    if (diff == NULL) {
      perror("malloc diff");
      return EXIT_FAILURE;
    }
    int num_diff = collect_distinct(lines[i], diff);
    printf("%s => \"%s\" (%d)\n", lines[i], diff, num_diff);

    int min_period = process_line(lines[i], diff, num_diff);
    res += min_period;
    printf("  => minimum period %d\n", min_period);

    free(diff);
  }
  printf("final res %d\n", res);
  free_file_lines(lines, num_lines);
  return 0;
}

// gcc -Wall -Wextra -g3 -I./lib -o ./2026/04/output/1 ./2026/04/1.c
// ./lib/base.c ./lib/hashtable.c
// ./2026/04/output/1
