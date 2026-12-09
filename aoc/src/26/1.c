#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>

#include "containers/darray.h"

int main() {
  FILE *f = fopen("assets/26/1/input.txt", "r");
  if (!f) {
    perror("fopen");
    return 1;
  }

  char *line = NULL;
  size_t cap = 0;
  ssize_t n = getline(&line, &cap, f);

  if (n >= 0) {
    if (n > 0 && line[n - 1] == '\n')
      line[n - 1] = '\0';
    printf("first line: %s\n", line);
  }

  free(line);
  fclose(f);
}