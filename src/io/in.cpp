#include "in.hpp"
#include "db/log/log_interface.hpp"
#include "db/log/logger.hpp"
#include "fcntl.h"
#include <cerrno>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <dirent.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

int import_file(const char *file_path, void *data) {
  strncpy(static_cast<char *>(data) + sizeof(size_t), file_path, 749);

  char *file_load = static_cast<char *>(data) + 751;

  int fd = open(file_path, O_RDONLY);
  if (fd < 0) {
    return fd;
  }
  struct stat f_stat;
  int ret = fstat(fd, &f_stat);
  if (ret != 0) {
    return ret;
  }
  size_t file_size = static_cast<size_t>(f_stat.st_size);
  ssize_t byt_read = read(fd, file_load, file_size);
  if (byt_read != 0) {
    return static_cast<int>(byt_read);
  }
  return 0;
}

int valid_file(const struct dirent *entry) {
  if (entry->d_type != DT_DIR) {
    return 0;
  }
  if (!strncmp(entry->d_name, ".", 5) || !strncmp(entry->d_name, "..", 5)) {
    return 0;
  }
  return 1;
}

int import_files(DIR *dir, char dir_path[600], void *data, size_t slot_size,
                 size_t num_to_load, log_queue *logger) {
  size_t num_load = 0;
  struct dirent *cur;

  while (num_load < num_to_load) {
    cur = readdir(dir);
    if (cur == NULL) {
      log n_log;
      char path[] = "";
      char desc[] = "null returned from dirent when not expected";
      in_event(SYS_IO_ERR, ERROR, path, desc, &n_log);
      insert(&n_log, logger);
      fprintf(stderr,
              "null dirent found before espected, loaded: %zu, expected: %zu\n",
              num_load, num_to_load);
      return -1;
    }

    if (!valid_file(cur)) {
      continue;
    }

    char file_path[750];
    strncpy(file_path, dir_path, 600);
    strcpy(file_path, "/");
    strncpy(file_path, cur->d_name, 149);

    int fd = open(file_path, O_RDONLY);
    if (fd < 0) {
      log n_log;
      char desc[] = "failed to open file desciptor";
      in_event(SYS_IO_ERR, ERROR, file_path, desc, &n_log);
      insert(&n_log, logger);
      fprintf(stderr, "failed to open file descriptor, path: %s, error: %s\n",
              file_path, strerror(errno));
      continue;
    }
  }
}

void files_info(const char *dir_path, size_t &max_size, size_t &num_files) {
  DIR *dir = opendir(dir_path);
  if (dir == NULL) {
    printf("dir not found is null\n");
    return;
  }
  struct dirent *dir_entry;
  char file_path[750];
  while ((dir_entry = readdir(dir)) != NULL) {
    strncpy(file_path, dir_path, 500);
    strcat(file_path, "/");
    strncat(file_path, dir_entry->d_name, 250);

    int fd = open(file_path, O_RDONLY);
    if (fd == -1) {

      continue;
    }

    struct stat f_stat;
    int ret = fstat(fd, &f_stat);
    if (ret != 0) {
      // todo
      continue;
    }
    if (static_cast<size_t>(f_stat.st_size) > max_size) {
      max_size = static_cast<size_t>(f_stat.st_size);
    }
    num_files++;
  }
  closedir(dir);
}
