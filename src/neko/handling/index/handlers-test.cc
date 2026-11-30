#include <type_traits>

#include <gmock/gmock.h>

#include "handlers.hpp"

namespace neko::handling::index {
namespace {

TEST(Neko, IndexRedirectsToStories) {
  testing::MockFunction<std::remove_reference_t<Respond>> respond;
  EXPECT_CALL(respond, Call(testing::NotNull()))
      .WillOnce([](const drogon::HttpResponsePtr &response) {
        EXPECT_EQ(response->getStatusCode(), drogon::k302Found);
        EXPECT_EQ(response->getHeader("location"), "/stories/list");
      });

  Handlers index;
  index.RedirectToStories(drogon::HttpRequest::newHttpRequest(),
                          respond.AsStdFunction());
}

TEST(Neko, HealthcheckReturnsSunglassesEmoji) {
  testing::MockFunction<std::remove_reference_t<Respond>> respond;
  EXPECT_CALL(respond, Call(testing::NotNull()))
      .WillOnce([](const drogon::HttpResponsePtr &response) {
        EXPECT_EQ(response->getStatusCode(), drogon::k200OK);
        EXPECT_EQ(response->getContentType(), drogon::CT_TEXT_PLAIN);
        EXPECT_EQ(response->getBody(), u8"😎");
      });

  Handlers index;
  index.Healthcheck(drogon::HttpRequest::newHttpRequest(),
                    respond.AsStdFunction());
}

} // namespace
} // namespace neko::handling::index
