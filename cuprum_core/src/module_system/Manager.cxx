module;
#include <filesystem>
module cuprum.module_system.manager;

import cuprum.config;
import cuprum.module_system.mod;
import cuprum.utils.dynamic_loader;
import cuprum.utils.logger;
import std;

namespace Cuprum::ModuleSystem::Manager {

auto ModuleManager::init(Cuprum::Config *config) -> ModuleManager {
  auto res = ModuleManager(config->module_path, config->modules_name);
  return res;
}

auto ModuleManager::load_modules(services_ptr services) -> ModuleManager {
  if (services == nullptr) { Cuprum::Utills::fatal("Internal error"); std::exit(1); }
  for (const auto &name : this->modules_name) {
    Cuprum::Utils::log((this->modules_path / name).string());
    auto file = this->modules_path / name;
    if (!std::filesystem::exists(file) ||
        !std::filesystem::is_directory(file)) { // Links are allowed
      Cuprum::Utils::fatal(
          std::format(
              "Module file not found! HINT: {}.(a/dylib/lib/dll/cdylib)", name));
      std::exit(1); // NOLINT(concurrency-mt-unsafe) because modules loading in
                    // one thread anyway
    }

    auto loader = Cuprum::Utils::DynamicLoader::DynamicLibrary{file};
    if (!loader.is_open()) {
      Cuprum::Utils::fatal(loader.last_error());
    }
    auto descFn = loader.symbol<descriptorFn>("get_descriptor");
    if (descFn == nullptr) {
      Cuprum::Utils::fatal(
          std::format("Function get_descriptor not found at Module: {}", name));
    }
    auto descFnAddr = reinterpret_cast<std::uintptr_t>(descFn);
    Utils::debug(
        std::format(std::dynamic_format("descFn of {} module addr: {:#x}"),
                    name, descFnAddr));
    auto descriptor = descFn();
    if (descriptor == nullptr) {
      Cuprum::Utils::fatal(
          std::format("Module Descriptor not found for {}", name));
      loader.close();
      std::exit(1);
    }
    if (descriptor->api_major < API_VERSION.min_api_ver) {
      Cuprum::Utils::fatal(std::format("Module api not supported"));
      loader.close();
      std::exit(1);
    }

    auto createFn =
        loader.symbol<ModuleSystem::createModuleFn>("create_module");
    if (createFn == nullptr) {
      Cuprum::Utils::fatal(
          std::format("create_module function not found at {}", name));
    }

    auto destroyFn =
        loader.symbol<ModuleSystem::destroyModuleFn>("destroy_module");
    if (destroyFn == nullptr) {
      Cuprum::Utils::fatal(
          std::format("destroy_module function not found at {}", name));
    }

    auto module = createFn(services);
  }
}
} // namespace Cuprum::ModuleSystem::Manager
