#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

#include "containers/darr.h"

int main() {
  // Open the input
  int f = open("assets/26/1/input.txt", O_RDONLY);
  if (f == -1) {
    printf("Failed to open file\n");
    return 1;
  }

  int *res = darrnew(64, sizeof(int));

  close(f);
}