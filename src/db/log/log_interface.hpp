#ifndef LOG_INGERFACE
#pragma once

#include <cstdint>
#include <cstdio>
enum broad_category {
  SYS_IO_ERR,
  SYS_IN_EVENT,
  USR_IO_ERR,
  PROC_ERR,

};

enum severity { INFO, DEBUG, WARNING, ERROR, SEVERE };

struct log {
  broad_category category;
  severity sev;

  uint64_t time_ms;

  char mess[750];
};

inline void in_event(broad_category cat_, severity sev_, char path[250],
                     char desc[250], struct log *log) {
  log->category = cat_;
  log->sev = sev_;

  snprintf(log->mess, 749, "in event, file: %.250s, event: %.250s", path, desc);
}

inline void in_error(broad_category cat_, severity sev_, char path[250],
                     char err_str[100], char info[150], struct log *log) {
  log->category = cat_;
  log->sev = sev_;

  snprintf(log->mess, 749,
           "in event, file: %.250s, err_str: %.100s, info: %.150s", path,
           err_str, info);
}

inline void proc_log(broad_category cat_, severity sev_, char path[250],
                     char err_str[100], char info[150], struct log *log) {
  log->category = cat_;
  log->sev = sev_;

  snprintf(log->mess, 749, "proc error, err: %s, path: %s, info: %s", err_str,
           path, info);
}

inline void out_log(broad_category cat_, severity sev_, char path[250],
                    char err_str[100], char info[150], struct log *log) {
  log->category = cat_;
  log->sev = sev_;

  snprintf(log->mess, 749, "proc error, err: %s, path: %s, info: %s", err_str,
           path, info);
}
#endif // !log_interface
