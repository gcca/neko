#include "db.hpp"

#include <trantor/utils/Logger.h>

namespace {

[[nodiscard]] sqlite3 *Fail(sqlite3 *db, const char *what) {
  LOG_ERROR << "neko: db " << what << ": " << sqlite3_errmsg(db);
  sqlite3_close_v2(db);
  return nullptr;
}

[[nodiscard]] sqlite3 *Open(const std::string &path, int flags,
                            const char *pragmas) {
  sqlite3 *db = nullptr;
  if (sqlite3_open_v2(path.c_str(), &db, flags | SQLITE_OPEN_FULLMUTEX,
                      nullptr) != SQLITE_OK) {
    return Fail(db, "open error");
  }

  sqlite3_busy_timeout(db, 5000);
  if (sqlite3_exec(db, pragmas, nullptr, nullptr, nullptr) != SQLITE_OK) {
    return Fail(db, "pragma error");
  }
  return db;
}

} // namespace

namespace neko::core::db {

sqlite3 *ConnectRW(const std::string &path) {
  return Open(path, SQLITE_OPEN_READWRITE,
              "PRAGMA journal_mode=WAL;"
              "PRAGMA synchronous=NORMAL;"
              "PRAGMA foreign_keys=ON;");
}

sqlite3 *ConnectRO(const std::string &path) {
  return Open(path, SQLITE_OPEN_READONLY,
              "PRAGMA foreign_keys=ON;"
              "PRAGMA query_only=ON;");
}

} // namespace neko::core::db
