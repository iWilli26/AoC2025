#include "../../lib/base.h"
#include "../../lib/hashtable.h"
#include "../../lib/map.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void to_octal(unsigned int value, char *octal) {
  char reversed[12];
  int length = 0;
  do {
    reversed[length] = '0' + value % 8;
    value /= 8;
    length++;
  } while (value != 0);

  for (int i = 0; i < length; i++) {
    octal[i] = reversed[length - 1 - i];
  }
  octal[length] = '\0';
}

void replace_all(const char *text, const char *from, const char *to,
                 char *result) {
  int fromLength = (int)strlen(from);
  int toLength = (int)strlen(to);
  int r = 0;
  for (int i = 0; text[i] != '\0'; i++) {
    if (strncmp(&text[i], from, fromLength) == 0) {
      memcpy(&result[r], to, toLength);
      r += toLength;
      i += fromLength - 1;
    } else {
      result[r] = text[i];
      r++;
    }
  }
  result[r] = '\0';
}

void process_button(char *button, int *res) {
  int arrowIndex = -1;
  for (int i = 0; button[i] != '\0'; i++) {
    if (button[i] == '-') {
      arrowIndex = i;
    }
  }

  if (button[0] == '*') {
    int value = atoi(&button[1]);
    *res *= value;
  } else if (button[0] == '/') {
    int value = atoi(&button[1]);
    *res /= value;
  } else if (button[0] == 'o') {
    char octal[12];
    to_octal((unsigned int)*res, octal);
    *res = atoi(octal);
  } else if (button[0] == 'b') {
    *res /= 10;
  } else if (arrowIndex > 0) {
    char *from = strndup(button, arrowIndex);
    char *to = &button[arrowIndex + 2];

    char current[12];
    snprintf(current, sizeof(current), "%d", *res);

    char *replaced = malloc(strlen(current) * (strlen(to) + 1) + 1);
    if (from == NULL || replaced == NULL) {
      perror("arrow button");
      exit(EXIT_FAILURE);
    }
    replace_all(current, from, to, replaced);
    *res = atoi(replaced);

    free(from);
    free(replaced);
  } else {
    int value = atoi(button);
    *res = *res * 10 + value;
  }
}

#define MAX_VALUE 9999

long long sum_reachable(char **buttons, int num_buttons, int *num_reachable) {
  bool seen[MAX_VALUE + 1] = {false};
  int queue[MAX_VALUE + 1];
  int head = 0;
  int tail = 0;

  seen[0] = true;
  queue[tail] = 0;
  tail++;

  long long sum = 0;
  while (head < tail) {
    int value = queue[head];
    head++;
    sum += value;

    for (int b = 0; b < num_buttons; b++) {
      int next = value;
      process_button(buttons[b], &next);
      if (next < 0 || next > MAX_VALUE || seen[next]) {
        continue;
      }
      seen[next] = true;
      queue[tail] = next;
      tail++;
    }
  }

  *num_reachable = tail;
  return sum;
}

int main(void) {
  int num_lines = 0;
  char **lines = read_file_lines("./2026/05/input.txt", &num_lines);
  if (lines == NULL || num_lines == 0) {
    return EXIT_FAILURE;
  }
  char *line = lines[0];
  int count = 0;
  for (const char *p = line; *p != '\0'; p++) {
    if (*p == '[')
      count++;
  }
  char **buttons = malloc(count * sizeof(char *));

  int n = 0;
  for (int i = 0; line[i] != '\0'; i++) {
    if (line[i] != '[') {
      continue;
    }
    char *close = strchr(&line[i], ']');
    if (close == NULL) {
      break;
    }
    int start = i + 1;
    int end = close - line;
    buttons[n] = strndup(&line[start], end - start);
    n++;
    i = end;
  }

  int num_reachable = 0;
  long long res = sum_reachable(buttons, n, &num_reachable);
  printf("reachable numbers: %d\n", num_reachable);

  char numbers[count];
  for (int i = 0; i < count; i++) {
    numbers[i] = i;
  }

  for (int b = 0; b < n; b++) {
    free(buttons[b]);
  }
  free(buttons);

  free_file_lines(lines, num_lines);

  printf("%lld\n", res);
  return 0;
}
