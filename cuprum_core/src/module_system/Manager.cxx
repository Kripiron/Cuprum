module;
#include <filesystem>
module cuprum.module_system.manager;

import cuprum.config;
import cuprum.module_system.mod;
import cuprum.utils.logger;
import std;

namespace Cuprum::ModuleSystem::Manager {

auto ModuleManager::init(Cuprum::Config *config) -> ModuleManager {
  auto res = ModuleManager(config->module_path, config->modules_name);
  return res;
}

auto ModuleManager::load_modules() -> ModuleManager {
  for (const auto &name : this->modules_name) {
    Cuprum::Utils::log((this->modules_path / name).string());
    auto file = this->modules_path / name;
    if (!std::filesystem::exists(file) ||
        !std::filesystem::is_directory(file)) { // Links are allowed
      Cuprum::Utils::log(
          "[Core] Module file not found! HINT: %module_name%.(a/dylib/lib/dll)",
          Utils::LogLevel::FATAL);
      std::exit(1);
    }
  }
}
} // namespace Cuprum::ModuleSystem::Manager
