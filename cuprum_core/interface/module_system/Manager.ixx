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

  auto load_modules() -> ModuleManager;

private:
  ModuleManager(std::filesystem::path path, std::vector<std::string> name)
      : modules_path{path}, modules_name{name} {}
  std::unordered_map<descriptor_ptr, module_ptr> loaded_modules;
  std::filesystem::path modules_path;
  std::vector<std::string> modules_name;
};

} // namespace Cuprum::ModuleSystem::Manager
