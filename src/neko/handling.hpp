#pragma once

#include <functional>

#include <drogon/HttpRequest.h>
#include <drogon/HttpResponse.h>

namespace neko::handling {

using Request = const drogon::HttpRequestPtr &;
using Respond = std::function<void(const drogon::HttpResponsePtr &)> &&;

} // namespace neko::handling
