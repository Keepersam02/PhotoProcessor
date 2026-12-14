#include <cstddef>
#include <cstdint>
#include <cstring>

struct metadata {
  uint64_t file_id;
  char file_path[1000];
  size_t file_size;
};

struct metadata_buffer {
  size_t num_slots;
  size_t front;

  metadata buffer[4000];
};

int insert_metadata(uint64_t process_id, char file_path[1000],
                    size_t file_size);

int get_metadata(uint64_t file_id, metadata *meta);
