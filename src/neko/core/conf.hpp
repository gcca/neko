#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

namespace neko::core::conf {

extern struct Settings {
  std::string dbpath = "data/neko.db";
  std::string host = "0.0.0.0";
  std::uint16_t port = 8000;
  std::size_t maxBodySize = 3 * 1024 * 1024;
} settings;

const Settings &Load();

} // namespace neko::core::conf
