#include "logger.hpp"
#include "sqlite3.h"
#include <cstdio>
#include <cstring>
#include <ctime>
#include <pthread.h>

void *log_loop(void *arg) {
  log_loop_args *args = static_cast<log_loop_args *>(arg);
  uint8_t *kill = args->kill;
  log_queue *logger = args->logger;
  sqlite3 *db = args->db;

  struct timespec del = {0, 1000000L};
  struct timespec rem;
  while (1) {
    if (*kill) {
      if (logger->empty) {
        break;
      }
    }
    log cur;
    int ret = get(&cur, logger);
    if (ret != 0) {
      nanosleep(&del, &rem); // give other funcs chance to grab lock
      continue;
    }

    int rc = add_db(&cur, db);
    if (rc != 0) {
      nanosleep(&del, &rem);
      continue;
    }

    nanosleep(&del, &rem); // give other code chance to grab lock
  }
  return NULL;
}

int insert(log *log_, log_queue *logger) {
  pthread_mutex_lock(&logger->mut);
  if (log_ == NULL) {
    pthread_mutex_unlock(&logger->mut);
    fprintf(stderr, "NULL log passed\n");
    return -1;
  }
  if (logger->full) {
    pthread_mutex_unlock(&logger->mut);
    return -1;
  }
  if (logger->empty) {
    logger->empty = false;
  }

  memcpy(&logs[logger->front], log_, sizeof(log));

  if (logger->front + 1 == logger->back) {
    logger->full = true;
  }

  if (logger->front + 1 == logger->capacity) {
    logger->front = 0;
  } else {
    logger->front++;
  }

  pthread_mutex_unlock(&logger->mut);
  fprintf(stderr, "inserted: %s\n", log_->mess);
  return 0;
}

int get(log *log_, log_queue *logger) {
  if (logger == NULL) {
    fprintf(stderr, "uninitialized logger passed\n");
    return -1;
  }
  pthread_mutex_lock(&logger->mut);
  if (logger->empty) {
    pthread_mutex_unlock(&logger->mut);
    return -1;
  }
  if (logger->full) {
    logger->full = false;
  }
  if (logger->back == logger->front) {
    logger->empty = true;
  }
  memcpy(log_, &logs[logger->back], sizeof(log));
  if ((logger->back + 1) == logger->capacity) {
    logger->back = 0;
  } else {
    logger->back++;
  }
  pthread_mutex_unlock(&logger->mut);
  fprintf(stderr, "retrieved: %s\n", log_->mess);
  return 0;
}

const char *insert_log = "INSERT INTO log (severity, category, time, "
                         "primary_info) VALUES (?, ?, ?, ?)";

int add_db(log *log, sqlite3 *db) {
  sqlite3_stmt *stmt;
  {
    int ret = sqlite3_prepare_v2(db, insert_log, -1, &stmt, 0);
    if (ret != SQLITE_OK) {
      fprintf(stderr, "failed to log entry: %s, err: %s\n", log->mess,
              sqlite3_errstr(ret));
      return -1;
    }
  }
  sqlite3_bind_int(stmt, 1, log->sev);
  sqlite3_bind_int(stmt, 2, log->category);
  sqlite3_bind_int64(stmt, 3, log->time_ms);
  sqlite3_bind_text(stmt, 4, log->mess, -1, SQLITE_STATIC);

  int ret = sqlite3_step(stmt);
  if (ret != SQLITE_DONE) {
    fprintf(stderr, "failed to log entry, insertion, entry: %s, err: %s\n",
            log->mess, sqlite3_errstr(ret));
    return -1;
  }
  return 0;
}
