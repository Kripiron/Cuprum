module cuprum.module_system.manager;

import cuprum.config;

namespace Cuprum::ModuleSystem::Manager {

auto ModuleManager::init(Cuprum::Config *config) -> ModuleManager {
  auto res = ModuleManager(config->module_path, config->modules_name);
  return res;
}
} // namespace Cuprum::ModuleSystem::Manager
