#include "libraw.h"
#include "libraw_const.h"
#include "proc/proc.hpp"
#include "gtest/gtest.h"
#include <cstdlib>
#include <filesystem>
#include <memory>
#include <system_error>
#include <vector>

namespace fs = std::filesystem;

class pre_proc : public testing::Test {
public:
  struct test_case {
    fs::path f_path;
    uint8_t return_error;
    int expected_error;
    std::unique_ptr<LibRaw> proc;
  };
  std::vector<test_case> test_cases;

  void SetUp() override {
    const char test_dir_path[750] =
        "/home/keepersam02/coding_projects/02-personal/"
        "PhotoProcessor/test/test_dir/01-in";
    int res = fs::exists(test_dir_path);
    ASSERT_EQ(res, true) << "testing directory not found: " << test_dir_path
                         << std::endl;

    fs::path test_dir(test_dir_path);
    int i = 0;
    for (fs::directory_entry entry : fs::directory_iterator(test_dir)) {
      if (entry.is_directory()) {
        continue;
      }
      auto raw = std::make_unique<LibRaw>(0);
      int lraw_ret = raw->open_file(entry.path().c_str());
      ASSERT_EQ(lraw_ret, LIBRAW_SUCCESS)
          << "failed to setup file: " << entry.path().c_str();
      raw->imgdata.params.output_color = 1;

      raw->imgdata.params.output_bps = 16;
      raw->imgdata.params.user_qual = 3;

      raw->unpack();
      raw->dcraw_process();

      test_cases.push_back(test_case{entry.path(), 0, 0, std::move(raw)});
      i++;
      if (i > 5) {
        break;
      }
    }
  }

  void TearDown() override {}
};

TEST_F(pre_proc, 16) {
  for (test_case &t_case : test_cases) {

    void *data = malloc(t_case.proc->imgdata.sizes.width *
                        t_case.proc->imgdata.sizes.height * 3 * sizeof(float));

    int res = normalize_16(t_case.proc.get(), static_cast<float *>(data));
    EXPECT_EQ(res, 0) << "failed case: " << t_case.f_path.c_str() << std::endl;
  }
}
