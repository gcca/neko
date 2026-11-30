#include <cstdio>
#include <cstdlib>

#include <drogon/HttpAppFramework.h>
#include <trantor/utils/Logger.h>

#include "neko/core/conf.hpp"

int main() {
  std::setvbuf(stdout, nullptr, _IOLBF, 0);
  const auto &settings = neko::core::conf::Load();

  LOG_INFO << "Starting neko (host " << settings.host << ", port "
           << settings.port << ')';

  drogon::app()
      .setFileTypes({})
      .setImplicitPageEnable(false)
      .setClientMaxBodySize(settings.maxBodySize)
      .setClientMaxMemoryBodySize(settings.maxBodySize)
      .addListener(settings.host, settings.port)
      .registerBeginningAdvice([&settings] {
        LOG_INFO << "Neko started on " << settings.host << ':' << settings.port;
      })
      .run();

  return EXIT_SUCCESS;
}
