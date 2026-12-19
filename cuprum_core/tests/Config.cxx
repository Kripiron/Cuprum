import cuprum.config;
import std;
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"

TEST_CASE("Default config testing") {
  auto config {Cuprum::Config{}};
  REQUIRE(config.ip == Cuprum::DEFAULT_IP);
  REQUIRE(config.max_players == Cuprum::DEFAULT_MAX_PLAYERS);
  REQUIRE(std::ranges::equal(config.modules_name, Cuprum::DEFAULT_MODULES));
  REQUIRE(config.port == Cuprum::DEFAULT_PORT);
  REQUIRE(config.world_path.string() == std::string{Cuprum::DEFAULT_WORLD_DIR_PATH});
  REQUIRE(config.module_path.string() == std::string{Cuprum::DEFAULT_MODULE_PATH});
}
