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
module;
#include <optional>
export module cuprum.module_system.manager;

import std;
import cuprum.config;
import cuprum.module_system.mod;
import cuprum.utils.dynamic_loader;

namespace Cuprum::ModuleSystem::Manager {
export class ModuleManager {
public:
  ~ModuleManager() = default;

  ModuleManager(const ModuleManager &) = delete;
  auto operator=(const ModuleManager &) -> ModuleManager & = delete;
  ModuleManager(ModuleManager &&) = default;
  auto operator=(ModuleManager &&) -> ModuleManager & = default;

  static auto init(Cuprum::Config *config, services_ptr services)
      -> ModuleManager;

  auto get_module(std::size_t at) noexcept -> std::optional<module_ptr> {
    if (at > loaded_modules.size()) {
      return std::nullopt;
    }
    return loaded_modules[at].get();
  }

  auto get_module(std::string_view name) noexcept -> std::optional<module_ptr> {
    return std::nullopt;
  }

  auto get_descriptor();

private:
  ModuleManager() {}
  auto load_modules(services_ptr services, std::filesystem::path module_path,
                    std::span<const std::string> module_name) -> void;
  std::vector<descriptor_ptr> descriptors;
  std::vector<module_uptr> loaded_modules;
};

}  // namespace Cuprum::ModuleSystem::Manager
