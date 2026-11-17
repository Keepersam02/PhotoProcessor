#include "db/db_manag.hpp"
#include "db/log/log_interface.hpp"
#include "db/log/logger.hpp"
#include "gtest/gtest.h"

#include <cstddef>
#include <cstdint>
#include <ctime>
#include <filesystem>
#include <pthread.h>
#include <unistd.h>

namespace fs = std::filesystem;

class logger_f : public ::testing::Test {
public:
  log events[10] = {{SYS_IN_EVENT, INFO, 0, "event1"},
                    {SYS_IN_EVENT, DEBUG, 0, "event2"},
                    {SYS_IN_EVENT, WARNING, 0, "event3"},
                    {SYS_IN_EVENT, ERROR, 0, "event4"},
                    {SYS_IN_EVENT, SEVERE, 0, "event5"},
                    {SYS_IN_EVENT, INFO, 0, "event6"},
                    {SYS_IN_EVENT, DEBUG, 0, "event7"},
                    {SYS_IN_EVENT, WARNING, 0, "event8"},
                    {SYS_IN_EVENT, ERROR, 0, "event9"},
                    {SYS_IN_EVENT, SEVERE, 0, "event10"}};

  fs::path db_path;

  size_t num_cases = 10;
  log_queue queue;
  sqlite3 *db;

protected:
  void SetUp() override {
    int ret = log_queue_init(&queue);
    ASSERT_EQ(ret, 0) << "failed initializing log queue";

    db_path = fs::temp_directory_path() / "bpp_test" / "bpp.db";
    {
      int ret2 = open_db(db_path.c_str(), &db);
      ASSERT_EQ(ret2, 0) << "fialed to initialize db";
    }
    fs::create_directory(fs::temp_directory_path() / "bpp_test");
  }
};

TEST_F(logger_f, insert) {
  for (size_t i = 0; i < num_cases; i++) {
    int ret = insert(&events[i], &queue);
    EXPECT_EQ(ret, 0) << "failed to insert case: " << events[i].mess;
    EXPECT_EQ(queue.back, 0);
    EXPECT_EQ(queue.front, i + 1);
  }
}

TEST_F(logger_f, get) {

  for (size_t i = 0; i < num_cases; i++) {
    int ret = insert(&events[i], &queue);
    EXPECT_EQ(ret, 0) << "failed to insert case: " << events[i].mess;
  }

  for (size_t i = 0; i < num_cases; i++) {
    log cur;
    int ret = get(&cur, &queue);
    EXPECT_EQ(ret, 0) << "expected success pull failed: " << events[i].mess;
  }
}
struct insert_t_arg {
  log *event;
  uint8_t *kill;
  log_queue *queue;
};

void *insert_t(void *arg) {
  insert_t_arg *args = static_cast<insert_t_arg *>(arg);
  log *event = args->event;
  uint8_t *kill = args->kill;
  log_queue *queue = args->queue;

  struct timespec delay = {0, 2000000};
  struct timespec rem;
  while (!*kill) {
    for (size_t i = 0; i < 10; i++) {
      int ret = insert(&event[i], queue);
      nanosleep(&delay, &rem);
    }
  }
  return NULL;
}

TEST_F(logger_f, loop_simple) {

  pthread_attr_t attr_1;

  int ret = pthread_attr_init(&attr_1);
  ASSERT_EQ(ret, 0);

  pthread_t logger_thread;
  uint8_t kill = 0;

  log_loop_args arg = {&queue, db, &kill};
  ret = pthread_create(&logger_thread, &attr_1, log_loop, &arg);

  pthread_attr_t attr_in;

  ret = pthread_attr_init(&attr_in);
  ASSERT_EQ(ret, 0);

  pthread_t in_thread;
  uint8_t kill_in = 0;

  insert_t_arg arg_2 = {events, &kill_in, &queue};
  ret = pthread_create(&in_thread, &attr_in, insert_t, &arg_2);
  ASSERT_EQ(ret, 0);

  sleep(1);
  kill = 1;
  kill_in = 1;

  pthread_join(logger_thread, NULL);
  pthread_join(in_thread, NULL);
}
