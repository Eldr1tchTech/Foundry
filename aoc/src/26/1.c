#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>

#include "containers/darray.h"
#include "defines.h"

int main() {
  FILE *f = fopen("assets/26/1/input.txt", "r");
  if (!f) {
    perror("fopen");
    return 1;
  }

  int *res = darrnew(64, sizeof(int));
  char *line = NULL;
  size_t cap = 0;
  ssize_t n;
  while ((n = getline(&line, &cap, f)) != -1) {
    if (n > 0 && line[n - 1] == '\n')
      line[n - 1] = '\0';
    int v = atoi(line);
    res = darradd(res, 1, &v);
  }

  int max = 0;
  darr_foreach(res, e) { max = MAX(max, *e); }

  int *freq = darrnew(max + 1, sizeof(int));
  _darrsetlen(freq, max + 1);
  darr_foreach(res, e) { freq[*e]++; }

  int nums[3] = {0};
  for (int i = 0; i < darrlen(freq); i++) {
    if (freq[i] > nums[0]) {
      nums[2] = nums[1];
      nums[1] = nums[0];
      nums[0] = freq[i];
    } else if (freq[i] > nums[1]) {
      nums[2] = nums[1];
      nums[1] = freq[i];
    } else if (freq[i] > nums[2]) {
      nums[2] = freq[i];
    }
  }

  printf("Nums: %d %d %d\n", nums[0], nums[1], nums[2]);

  int a = nums[0] * nums[1] * nums[2];
  printf("%d\n", a);

  free(line);
  darrfree(freq);
  darrfree(res);
  fclose(f);
}