#include <dirent.h>
#include <pthread.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <unistdio.h>

typedef struct {
  char filename[1024];
  FILE *fp;
  char *search;

} Args;
int findSubstring(const char *main_string, const char *pattern) {
  for (size_t i = 0; i < strlen(main_string); i++) {
    size_t k = i;
    for (size_t j = 0; j < strlen(pattern); j++) {
      if (main_string[k] == pattern[j] && j == strlen(pattern) - 1) {
        return 0;
      } else if (main_string[k] == pattern[j] && k < strlen(main_string) - 1) {
        k++;
      } else {
        break;
      }
    }
  }
  return 1;
}
void *worker(void *arg) {

  Args *a = arg;
  char line[256];

  // for tracking line numbers in the file
  int counter = 0;
  while (fgets(line, sizeof(line), a->fp)) {
    int match = findSubstring(line, a->search);
    if (match == 0) {
      printf("%s %d: %s", a->filename, counter, line);
    }
    counter++;
  }
  fclose(a->fp);
}
int findRegex(char *filename, FILE *fp, char *search) {

  char line[256];

  // for tracking line numbers in the file
  int counter = 0;
  while (fgets(line, sizeof(line), fp)) {
    int match = findSubstring(line, search);
    if (match == 0) {
      printf("%s %d: %s", filename, counter, line);
    }
    counter++;
  }

  return 0;
}

// NOTE: bloated and gross
int searchDirectory(char dirname[], char *search[]) {
  size_t arg_cap = 1;
  size_t arg_len = 0;
  Args *args = malloc(arg_cap * sizeof(Args));

  size_t thread_cap = 1;
  size_t thread_len = 0;
  pthread_t *threads = malloc(thread_cap * sizeof(*threads));

  char path[1024];
  strcpy(path, dirname);
  strcat(path, "/");
  char *s1 = ".";
  char *s2 = "..";

  DIR *dir = opendir(dirname);
  if (dir == NULL) {
    printf("dir error");
    return 1;
  }
  struct dirent *entry;
  while ((entry = readdir(dir)) != NULL) {
    if (entry->d_type == 8 && strcmp(entry->d_name, s1) != 0 &&
        strcmp(entry->d_name, s2) != 0) {
      char searchpath[1024];
      strcpy(searchpath, path);
      strcat(searchpath, entry->d_name);
      FILE *fp = fopen(searchpath, "r");
      if (fp != NULL) {
        // would like to use pthreads here.
        if (arg_cap == arg_len) {
          args = realloc(args, arg_cap * 2 * sizeof(Args));
          if (args == NULL) {
            return -1;
          }
          arg_cap = arg_cap * 2;
        }
        strcpy(args[arg_len].filename, searchpath);
        args[arg_len].fp = fp;
        args[arg_len].search = *search;
        if (thread_len == thread_cap) {
          threads = realloc(threads, thread_cap * 2 * sizeof(*threads));
          if (threads == NULL) {
            return -1;
          } else {
            thread_cap = thread_cap * 2;
          }
        }
        thread_len++;
        arg_len++;
        //        int found = findRegex(searchpath, fp, *search);
        //        if (found != 0) {
        //          printf("error opening %s", entry->d_name);
        //        }
      }

    } else if (entry->d_type == 4 && strcmp(entry->d_name, s1) != 0 &&
               strcmp(entry->d_name, s2) != 0) {
      char searchpath[1024];
      strcpy(searchpath, path);
      strcat(searchpath, entry->d_name);
      searchDirectory(searchpath, search);
    }
  }
  for (size_t i = 0; i < thread_len; i++) {
    pthread_create(&threads[i], NULL, worker, &args[i]);
  }
  for (size_t i = 0; i < thread_len; i++) {
    pthread_join(threads[i], NULL);
  }
  free(threads);
  free(args);
  closedir(dir);
  return 0;
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    return 1;
  }
  char *search = argv[1];

  char path[1024];
  if (argc == 3) {
    strcpy(path, argv[2]);
  } else {
    strcpy(path, ".");
  }

  //  char *buf[1024];
  //  getcwd(*buf, sizeof(char[1024]));
  searchDirectory(path, &search);

  return 0;
}
