#include "types/metadata_buffer.hpp"
#include <cstdint>
#include <cstring>
#include <sys/types.h>

metadata_buffer metadata_buff;

int insert_metadata(uint64_t process_id, char file_path[1000],
                    size_t file_size) {
  if (metadata_buff.front == (metadata_buff.num_slots - 1)) {
    return -1;
  }
  uint64_t file_id = process_id << 48;
  file_id += metadata_buff.front;

  metadata meta;
  strncpy(meta.file_path, file_path, 1000);
  meta.file_id = file_id;
  meta.file_size = file_size;

  metadata_buff.buffer[metadata_buff.front + 1] = meta;
  metadata_buff.front++;
  return 0;
}

int get_metadata(uint64_t file_index, metadata *meta) {
  uint64_t index = file_index & 0x0000FFFFFFFFFFFF;
  if (index > metadata_buff.front) {
    return -1;
  }
  memcpy(meta, &metadata_buff.buffer[index], sizeof(metadata));
  return 0;
}
