#include <stdio.h>
#include <string.h>
void failfunction(char p[], int m, int h[]) {
  int i, j; i = 1; j = 0; h[0] = 0;
  while (i < m) {
    if (p[j] == p[i]) {
      h[i] = j + 1; i = i + 1; j = j + 1;
    } else if (j > 0) {
      j = h[j - 1];
    } else {
      h[i] = 0; i = i + 1;
    }
  }
}
int kmp(char t[], char p[]) {
  int n, m, h[100]; n = strlen(t); m = strlen(p); failfunction(p, m, h);
  int i, j; i = 0; j = 0;
  while (i < n) {
    if (p[j] == t[i]) {
      if (j == m - 1) return i - j;
      i++; j++;
    } else if (j > 0) {
      j = h[j - 1];
    } else {
      i++;
    }
  }
  return -1;
}
int main() {
  char t[200], p[100];
  printf("Enter text T:");
  scanf("%s", t);
  printf("Enter pattern P:");
  scanf("%s", p); int pos; pos = kmp(t, p);
  if (pos != -1) printf("pattern found at index %d\n", pos);
  else printf("pattern not found\n");
  return 0;
}
