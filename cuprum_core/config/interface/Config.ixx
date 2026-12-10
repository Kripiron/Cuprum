// 2-Clause BSD(FreeBSD) License
//
// Copyright (c) 2026 kripiron.
// Redistribution and use in source and binary forms, with or without
// modification, are permitted provided that the following conditions are met:
//
// 1. Redistributions of source code must retain the above copyright notice,
// this list of conditions and the following disclaimer.
//
// 2. Redistributions in binary form must reproduce the above copyright notice,
// this list of conditions and the following disclaimer in the documentation
// and/or other materials provided with the distribution.
//
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS “AS IS”
// AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
// IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
// ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
// LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
// CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
// SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
// INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
// CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
// ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
// POSSIBILITY OF SUCH DAMAGE.
//
//

export module cuprum.config;

import tomlplusplus;
import std;

namespace Cuprum {
export std::uint16_t constexpr DEFAULT_PORT = 25566;
export std::uint32_t constexpr DEFAULT_MAX_PLAYERS = 20;
export std::string_view constexpr DEFAULT_IP = "127.0.0.1";
export std::string_view constexpr DEFAULT_CONFIG_PATH = "config.toml";
export std::string_view constexpr DEFAULT_WORLD_DIR_PATH = "world";
export std::string_view constexpr DEFAULT_MODULE_PATH = "modules";
export std::array<std::string_view, 2> constexpr DEFAULT_MODULES = {
    "cuprum_net",
    "cuprum_auth",
};

export struct Config {
  std::uint16_t port{DEFAULT_PORT};
  std::uint32_t max_players{DEFAULT_MAX_PLAYERS};
  std::string ip{DEFAULT_IP};
  std::filesystem::path module_path{DEFAULT_MODULE_PATH};
  std::filesystem::path world_path{DEFAULT_WORLD_DIR_PATH};
  std::vector<std::string> modules_name{DEFAULT_MODULES.begin(),
                                        DEFAULT_MODULES.end()};
};

export auto init_config(
    std::optional<std::string_view> config_path = std::nullopt) -> Config {
  auto cfg = Config{};
  auto config_path_ = config_path.value_or(DEFAULT_CONFIG_PATH);

  if (std::filesystem::exists(config_path_)) {
    toml::table tbl;
    try {
      tbl = toml::parse_file(config_path_);
      cfg.ip = tbl.at_path("general.ip").value_or(DEFAULT_IP);
      cfg.port = tbl.at_path("general.port").value_or(DEFAULT_PORT);
      cfg.world_path =
          tbl.at_path("general.world_path").value_or(DEFAULT_WORLD_DIR_PATH);
      cfg.max_players =
          tbl.at_path("general.max_players").value_or(DEFAULT_MAX_PLAYERS);
      cfg.module_path =
          tbl.at_path("module.module_path").value_or(DEFAULT_MODULE_PATH);
      if (auto *arr = tbl.at_path("module.modules").as_array()) {
        cfg.modules_name.clear();
        cfg.modules_name.reserve(arr->size());
        for (auto &&elem : *arr) {
          if (auto val = elem.value<std::string>()) {
            cfg.modules_name.push_back(val.value());
          }
        }
      }
    } catch (const toml::parse_error &err) {
      std::cerr << "Parsing failed:\n" << err << "\n";
      return cfg;
    }
  }

  return cfg;
}
}  // namespace Cuprum
