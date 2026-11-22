#include <filesystem>
#include <string>

#include <gtest/gtest.h>
#include <unistd.h>

#include "neko/core/db.hpp"

namespace neko::core::db {
namespace {

class ConnectTest : public testing::Test {
protected:
  void SetUp() override {
    path_ = std::filesystem::temp_directory_path() /
            ("neko-db-test-" + std::to_string(::getpid()) + ".db");
    Remove();
    sqlite3 *db = nullptr;
    ASSERT_EQ(sqlite3_open(path_.c_str(), &db), SQLITE_OK);
    ASSERT_EQ(sqlite3_exec(db, "CREATE TABLE t (x INTEGER)", nullptr, nullptr,
                           nullptr),
              SQLITE_OK);
    sqlite3_close(db);
  }
  void TearDown() override { Remove(); }

  void Remove() {
    for (const char *suffix : {"", "-wal", "-shm"}) {
      std::filesystem::remove(path_.string() + suffix);
    }
  }

  std::filesystem::path path_;
};

TEST_F(ConnectTest, ReadOnlyRejectsWrites) {
  const Db db(ConnectRO(path_.string()));
  ASSERT_NE(db, nullptr);
  EXPECT_EQ(sqlite3_exec(db.get(), "SELECT count(*) FROM t", nullptr, nullptr,
                         nullptr),
            SQLITE_OK);
  EXPECT_NE(sqlite3_exec(db.get(), "INSERT INTO t VALUES (1)", nullptr, nullptr,
                         nullptr),
            SQLITE_OK);
}

TEST_F(ConnectTest, ReadWriteAcceptsWrites) {
  const Db db(ConnectRW(path_.string()));
  ASSERT_NE(db, nullptr);
  EXPECT_EQ(sqlite3_exec(db.get(), "INSERT INTO t VALUES (1)", nullptr, nullptr,
                         nullptr),
            SQLITE_OK);
}

TEST_F(ConnectTest, MissingFileFails) {
  const auto missing = path_.string() + ".missing";
  EXPECT_EQ(ConnectRO(missing), nullptr);
  EXPECT_EQ(ConnectRW(missing), nullptr);
  EXPECT_FALSE(std::filesystem::exists(missing));
}

} // namespace
} // namespace neko::core::db
