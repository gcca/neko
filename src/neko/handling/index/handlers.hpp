#pragma once

#include <drogon/HttpController.h>

#include "../../handling.hpp"

namespace neko::handling::index {

class Handlers : public drogon::HttpController<Handlers> {
public:
  METHOD_LIST_BEGIN
  ADD_METHOD_TO(Handlers::RedirectToStories, "/", drogon::Get);
  ADD_METHOD_TO(Handlers::Health, "/health", drogon::Get);
  METHOD_LIST_END

  void RedirectToStories(Request request, Respond respond) const;
  void Health(Request request, Respond respond) const;
};

} // namespace neko::handling::index
