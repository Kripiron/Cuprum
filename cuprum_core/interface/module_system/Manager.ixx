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
  ModuleManager &operator=(const ModuleManager &) = delete;
  ModuleManager(ModuleManager &&) = default;
  ModuleManager &operator=(ModuleManager &&) = default;

  static auto init(Cuprum::Config *config) -> ModuleManager;

  auto load_modules(services_ptr services) -> ModuleManager;

private:
  ModuleManager(std::filesystem::path path, std::vector<std::string> name)
      : modules_path{path}, modules_name{name} {}
  std::unordered_map<descriptor_ptr, module_ptr> loaded_modules;
  std::filesystem::path modules_path;
  std::vector<std::string> modules_name;
};

} // namespace Cuprum::ModuleSystem::Manager
