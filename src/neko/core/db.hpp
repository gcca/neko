#pragma once

#include <memory>
#include <string>

#include <sqlite3.h>

namespace neko::core::db {

struct Close {
  void operator()(sqlite3 *db) const { sqlite3_close_v2(db); }
};
using Db = std::unique_ptr<sqlite3, Close>;

[[nodiscard]] sqlite3 *ConnectRW(const std::string &path);
[[nodiscard]] sqlite3 *ConnectRO(const std::string &path);

} // namespace neko::core::db
