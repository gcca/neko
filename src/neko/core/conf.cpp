#include "conf.hpp"

#include <cstdlib>

namespace neko::core::conf {

Settings settings;

const Settings &Load() {
  if (const char *dbPath = std::getenv("DBPATH"); dbPath && *dbPath) {
    settings.dbpath = dbPath;
  }
  return settings;
}

} // namespace neko::core::conf
