#include <ctype.h>
#include <stdio.h>

int main() {

  int words;
  int lines;
  int chars;
  int ch;

  ch = getchar();
  while (ch != EOF) {
    unsigned char c = (unsigned char)ch;
    if (isspace(c) && c != '\n') {
      words++;
      chars++;
      ch = getchar();
    } else if (c == '\n') {
      lines++;
      chars++;
      words++;
      ch = getchar();
    } else {
      chars++;
      ch = getchar();
    }
  }
  printf("%d %d %d", lines, words, chars);
  return 0;
}
