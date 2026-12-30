#include <bits/pthreadtypes.h>
#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <unistdio.h>

int findRegex(FILE *fp, char *search) {
  printf("inside find regex");

  char line[256];

  while (fgets(line, sizeof(line), fp)) {
    printf("%s", line);
  }

  return 0;
}

int searchDirectory(char dirname[], char *search[]) {

  char *s1 = ".";
  char *s2 = "..";

  DIR *dir = opendir(dirname);
  struct dirent *entry;
  while ((entry = readdir(dir)) != NULL) {
    if (entry->d_type == 8) {
      FILE *fp = fopen(entry->d_name, "r");
      if (fp != NULL) {
        int found = findRegex(fp, *search);
        if (found != 0) {
          printf("error opening %s", entry->d_name);
        }
      }

    } else if (entry->d_type == 4 && strcmp(entry->d_name, s1) != 0 &&
               strcmp(entry->d_name, s2) != 0) {
      searchDirectory(entry->d_name, search);
    }

    puts(entry->d_name);
    printf("%d", entry->d_type);
    printf("\n");
  }
  closedir(dir);
  return 0;
}

int main(int argc, char *argv[]) {
  printf("%ld\n", (long)__STDC_VERSION__);
  if (argc < 2) {
    return 1;
  }
  char *search = argv[1];

  //  char *buf[1024];
  //  getcwd(*buf, sizeof(char[1024]));
  searchDirectory(".", &search);

  return 0;
}
