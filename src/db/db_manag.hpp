#include "sqlite3.h"

const int NUMBER_TABLES = 1;

int open_db(const char *path, sqlite3 **db);
