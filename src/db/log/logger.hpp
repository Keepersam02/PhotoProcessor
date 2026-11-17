#ifndef LOGGER
#define LOGGER

#include "log_interface.hpp"
#include "pthread.h"
#include "sqlite3.h"
#include <cerrno>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <pthread.h>

const size_t q_capacity = 250;

inline log logs[q_capacity];

struct log_queue {
  size_t capacity;
  size_t size;
  size_t front;
  size_t back;

  uint8_t empty;
  uint8_t full;

  pthread_mutex_t mut;
};

inline int log_queue_init(log_queue *logger) {
  logger->capacity = q_capacity;
  logger->size = 0;
  logger->front = 0;
  logger->back = 0;
  logger->empty = true;
  int ret = pthread_mutex_init(&logger->mut, NULL);
  if (ret != 0) {
    fprintf(stderr, "error initializing mutex, err: %s\n", strerror(errno));
    return -1;
  }
  return 0;
}

int insert(log *log_, log_queue *logger);

int get(log *log_, log_queue *logger);

int log_loop(log_queue *logger);

struct log_loop_args {
  log_queue *logger;
  sqlite3 *db;
  uint8_t *kill;
};

void *log_loop(void *arg);

int add_db(log *log, sqlite3 *db);

#endif // !logger
