#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <sys/dir.h>
#include <sys/types.h>

#define ARENA_IMPLEMENTATION
#include "arena.h"

#define PCH_REALLOC(A, P, N) (arena_realloc(A, P, N, sizeof(void *)))
#define PCH_FREE(A, P) ((void)0)

#define PCH_DS_IMPLEMENTATION
#include "pch_ds.h"

void parse_dirs(const char *path, char ***includes, const char *pattern,
                size_t len, char **ignores, size_t ignores_len);

static int check_ignores(char *name, char **ignores, size_t len);

typedef struct {
  char *key;
  int value;
} StringMap;

int main(int argc, char **argv) {
  Arena arena = arena_create(mega_byte * 4);
  char **includes = NULL;
  StringMap *unique = NULL;
  size_t i = 0;
  size_t len = 0;
  char **ignores = NULL;
  size_t ignores_len;

  getchar();
  if (argc < 2) {
    printf("USAGE: ./find_classes <start_with_pattern> <ignores>\n");
    return 1;
  } else if (argc > 2) {
    ignores = argv + 2;
    ignores_len = argc - 2;
  }

  len = strlen(argv[1]);

  arrinit(includes, &arena);
  shinit(unique, &arena);

  parse_dirs(".", &includes, argv[1], len, ignores, ignores_len);

  printf("match: %zu\nall matchs:\n", arrlen(includes));

  for (i = 0; i < arrlen(includes); i++) {
    shput(unique, includes[i], 4);
    printf("%s", includes[i]);
  }

  printf("------------\nunique entries: %zu\nall uniques: \n", arrlen(unique));
  for (i = 0; i < arrlen(unique); i++) {
    printf("%s", unique[i].key);
  }
  printf("unique entries: %zu\n", arrlen(unique));

  // free the strdups
  for (i = 0; i < arrlen(includes); i++) {
    free(includes[i]);
  }

  arena_destroy(&arena);
  return 0;
}

static int check_ignores(char *name, char **ignores, size_t len) {
  size_t i = 0;
  if (ignores == NULL)
    return 0;
  for (i = 0; i < len; i++) {
    if (0 == strcmp(name, ignores[i])) {
      return 1;
    }
  }
  return 0;
}

void parse_dirs(const char *path, char ***includes, const char *pattern,
                size_t len, char **ignores, size_t ignores_len) {
  DIR *dir = opendir(path);
  struct dirent *dp = NULL;
  char buff[256];
  char *line = NULL;
  size_t linecap = 0;
  ssize_t linelen;
  FILE *fd = NULL;

  while ((dp = readdir(dir)) != NULL) {
    if (strcmp(dp->d_name, ".") == 0 || strcmp(dp->d_name, "..") == 0 ||
        check_ignores(dp->d_name, ignores, ignores_len))
      continue;
    switch (dp->d_type) {
    case DT_DIR:
      // printf("%s/%s is a dir\n", path, dp->d_name);
      sprintf(buff, "%s/%s", path, dp->d_name);
      parse_dirs(buff, includes, pattern, len, ignores, ignores_len);
      break;
    case DT_REG:
      // printf("%s/%s is a file\n", path, dp->d_name);
      sprintf(buff, "%s/%s", path, dp->d_name);
      fd = fopen(buff, "r");
      while ((linelen = getline(&line, &linecap, fd)) > 0) {
        if (strncmp(line, pattern, len) == 0) {
          arrpush(*includes, strdup(line));
        }
      }
      break;
    case DT_UNKNOWN:
    case DT_FIFO:
    case DT_CHR:
    case DT_BLK:
    case DT_LNK:
    case DT_SOCK:
    case DT_WHT:
      printf("we don't care\n");
      break;
    }
  }

  if (fd)
    fclose(fd);
}
