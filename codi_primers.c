#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

int es_primer(int n) {
  int primer = 1;
  for (int i = 2; i <= n/i && primer; i++) {
    if (n%i == 0) primer = 0;
  }
  return primer;
}

int main(int argc, char *argv[]) {
  int n = atoi(argv[1]);
  int m = atoi(argv[2]);
  int numPrimers = 0;
  for (int i = n; i <= m; i++) {
    if (es_primer(i)) numPrimers++;
  }
  if (n == 1) numPrimers--;
  char buffer[12];
  snprintf(buffer, sizeof(buffer), "%d", numPrimers);
  write(1, buffer, strlen(buffer));
}
