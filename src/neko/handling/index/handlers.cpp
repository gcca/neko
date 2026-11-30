#include "handlers.hpp"

namespace neko::handling::index {

void Handlers::RedirectToStories(Request, Respond respond) const {
  respond(drogon::HttpResponse::newRedirectionResponse("/stories/list"));
}

void Handlers::Healthcheck(Request, Respond respond) const {
  auto response = drogon::HttpResponse::newHttpResponse(drogon::k200OK,
                                                        drogon::CT_TEXT_PLAIN);
  response->setBody(u8"😎");
  respond(response);
}

} // namespace neko::handling::index
