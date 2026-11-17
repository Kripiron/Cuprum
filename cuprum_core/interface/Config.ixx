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
std::uint16_t constexpr DEFAULT_PORT = 25566;
std::uint32_t constexpr DEFAULT_MAX_PLAYERS = 20;
std::string_view constexpr DEFAULT_IP = "127.0.0.1";
std::string_view constexpr DEFAULT_CONFIG_PATH = "config.toml";
std::string_view constexpr DEFAULT_WORLD_DIR_PATH = "world";

export struct Config {
  std::uint16_t port{DEFAULT_PORT};
  std::uint32_t max_players{DEFAULT_MAX_PLAYERS};
  std::string ip{DEFAULT_IP};
  std::filesystem::path world_path{DEFAULT_WORLD_DIR_PATH};
};

export auto init_config() -> Config {
  auto cfg = Config{};

  if (std::filesystem::exists(DEFAULT_CONFIG_PATH)) {
    toml::table tbl;
    try {
      tbl = toml::parse_file(DEFAULT_CONFIG_PATH);
      cfg.ip = tbl["general"]["ip"].value_or(DEFAULT_IP);
      cfg.port = tbl["general"]["port"].value_or(DEFAULT_PORT);
      cfg.world_path =
          tbl["general"]["world_path"].value_or(DEFAULT_WORLD_DIR_PATH);
      cfg.max_players = tbl["general"]["max_players"].value_or(DEFAULT_MAX_PLAYERS);
    } catch (const toml::parse_error &err) {
      std::cerr << "Parsing failed:\n" << err << "\n";
      return {};
    }
  }

  return cfg;
}
} // namespace Cuprum
