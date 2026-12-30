#include <errno.h>
#include <inttypes.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("\n");
  } else {
    for (int i = 1; i < argc; i++) {
      FILE *fp = fopen(argv[i], "r");
      int ch;
      if (fp == NULL) {
        return errno;
      }
      ch = fgetc(fp);
      while (ch != EOF) {
        putchar(ch);
        ch = fgetc(fp);
      }
      fclose(fp);
    }
  }
  return 0;
}
