#pragma once

#include <drogon/HttpController.h>

#include "../../handling.hpp"

namespace neko::handling::stories {

class Handlers : public drogon::HttpController<Handlers> {
public:
  METHOD_LIST_BEGIN
  ADD_METHOD_TO(Handlers::List, "/stories/list", drogon::Get);
  ADD_METHOD_TO(Handlers::Stylesheet, "/stories/stories.css", drogon::Get);
  METHOD_LIST_END

  void List(Request request, Respond respond) const;
  void Stylesheet(Request request, Respond respond) const;
};

} // namespace neko::handling::stories
