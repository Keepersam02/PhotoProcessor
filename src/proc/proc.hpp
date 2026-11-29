#include "libraw.h"
#include <cstddef>

int debayer_write(char *out_path, void *file, size_t file_size);

int debayer(LibRaw *raw_proc, void *file, size_t file_size);

int normalize_16(LibRaw *raw_proc, float *data);
