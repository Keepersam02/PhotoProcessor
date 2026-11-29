#include "proc.hpp"
#include "libraw.h"
#include <cstddef>
#include <cstring>
#include <unistd.h>

extern char main_slab[2000000000];

int debayer_write(char *out_path, void *file, size_t file_size) {
  LibRaw raw_proc(0);

  {
    int ret = raw_proc.open_buffer(static_cast<char *>(file), file_size);
    if (ret != 0) {
      return ret;
    }
  }
  // raw_proc.imgdata.params.gamm[0] = 4.5f;
  // raw_proc.imgdata.params.gamm[1] = 1/2.222;
  raw_proc.imgdata.params.output_color = 1;

  raw_proc.imgdata.params.output_bps = 16;
  raw_proc.imgdata.params.user_qual = 3;

  raw_proc.unpack();
  raw_proc.dcraw_process();

  raw_proc.dcraw_ppm_tiff_writer(out_path);
  return 0;
}

int debayer(LibRaw *raw_proc, void *file, size_t file_size) {
  int open_r = raw_proc->open_buffer(static_cast<char *>(file), file_size);
  if (open_r != 0) {
    // todo use the error logger
  }

  raw_proc->imgdata.params.output_color = 1;

  raw_proc->imgdata.params.output_bps = 16;
  raw_proc->imgdata.params.user_qual = 3;

  raw_proc->unpack();
  raw_proc->dcraw_process();
  return 0;
}

int normalize_16(LibRaw *raw_proc, float *data) {
  size_t num_pixels =
      raw_proc->imgdata.sizes.height * raw_proc->imgdata.sizes.width * 3;
  size_t padding = 8 - (num_pixels % 8);

  uint16_t row_unproc[8];

  //
  for (size_t i = 0; i < raw_proc->imgdata.sizes.height; i++) {

    // handle 8 pixels at a time leave padding operation for after loop
    for (size_t j = 0; i < raw_proc->imgdata.sizes.width; i += 8) {
      void *res = memmove(row_unproc, &raw_proc->imgdata.image[i][j], 16);
      for (size_t k = 0; k < 8; k++) {
        *(data + (i * raw_proc->imgdata.sizes.height) + j + k) =
            static_cast<float>(row_unproc[k]) / 65535.0f;
      }
    }
    // add padded 0s, account for width being one too large?
    memmove(row_unproc,
            &raw_proc->imgdata
                 .image[i][raw_proc->imgdata.sizes.width - padding - 1],
            padding);
    for (size_t l = padding; l < 8; l++) {
      if (l > padding) {
        //          row ofset calc
        *(data + (i * raw_proc->imgdata.sizes.width) +
          //          move to where padding needs to begin
          raw_proc->imgdata.sizes.width - padding - 1 + l) = 0;
        continue;
      }
      *(data + (i * raw_proc->imgdata.sizes.width) +
        raw_proc->imgdata.sizes.width - padding - 1 + l) =
          static_cast<float>(row_unproc[l]) / 65535.0f;
    }
  }
  return 0;
}
