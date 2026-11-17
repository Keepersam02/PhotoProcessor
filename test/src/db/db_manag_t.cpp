#include "db/db_manag.hpp"
#include "gtest/gtest.h"
#include <filesystem>
#include <sys/stat.h>
#include <system_error>

namespace fs = std::filesystem;

class db_manag_fix : public ::testing::Test {
public:
  fs::path dir_path;

protected:
  void SetUp() override {
    {
      dir_path = fs::temp_directory_path() / "bpp_db_test";
      std::error_code ret;
      std::filesystem::create_directory(dir_path, ret);
      ASSERT_EQ(ret.value(), 0)
          << "failed to init test direcotory db, err: " << ret.message();
      ASSERT_EQ(fs::exists(dir_path), true)
          << "supposedly created directory doesnt exit";
    }
  }

  void TearDown() override { std::filesystem::remove_all(dir_path); }
};

TEST_F(db_manag_fix, init) {
  fs::path db_path_ = dir_path / "temp_db.db";
  const char *db_path = db_path_.c_str();

  sqlite3 *db;
  int ret = open_db(db_path, &db);
  EXPECT_EQ(ret, 0) << "unexpected error opening db, path: " << db_path;
}
