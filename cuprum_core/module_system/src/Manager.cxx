module cuprum.module_system.manager;

import cuprum.config;
import cuprum.module_system.mod;
import cuprum.utils.dynamic_loader;
import cuprum.logging;
import std;

namespace Cuprum::ModuleSystem::Manager {

auto ModuleManager::init(Cuprum::Config *config, services_ptr services)
    -> ModuleManager {
  auto res = ModuleManager{};
  if (services == nullptr) {
    Cuprum::Logging::fatal(
        "Internal contract error: ServerServices are nullptr. "
        "Pls, say about it to developers. Thanks! =^-^=");
    std::exit(-1);
  }

  res.load_modules(services, config->module_path, config->modules_name);

  return res;
}

auto ModuleManager::load_modules(services_ptr services,
                                 std::filesystem::path module_path,
                                 std::span<const std::string> module_name)
    -> void {
  auto modules_count = module_name.size();

  this->descriptors.reserve(modules_count);
  this->loaded_modules.reserve(modules_count);

  for (const auto &name : module_name) {
    Cuprum::Logging::log((module_path / name).string());
    auto file = module_path / name;
    if (!std::filesystem::exists(file) ||
        !std::filesystem::is_directory(file)) {  // Links are allowed
      Cuprum::Logging::fatal(std::format(
          "Module file not found! HINT: {}.(a/dylib/lib/dll/cdylib)", name));
      std::exit(1);  // NOLINT(concurrency-mt-unsafe) because modules loading in
                     // one thread anyway
    }

    auto loader = Utils::DynamicLoader::DynamicLibrary{file};
    if (!loader.is_open()) {
      Logging::fatal(loader.last_error());
    }
    auto descFn = loader.symbol<descriptorFn>("get_descriptor");
    if (descFn == nullptr) {
      Logging::fatal(
          std::format("Function get_descriptor not found at Module: {}", name));
    }
    auto descFnAddr = reinterpret_cast<std::uintptr_t>(descFn);
    Logging::debug(
        std::format(std::dynamic_format("descFn of {} module addr: {:#x}"),
                    name, descFnAddr));
    auto *descriptor = descFn();
    if (descriptor == nullptr) {
      Logging::fatal(std::format("Module Descriptor not found for {}", name));
      loader.close();
      std::exit(1);
    }
    if (descriptor->api_major < API_VERSION.min_api_ver) {
      Logging::fatal(std::format("Module api not supported"));
      loader.close();
      std::exit(1);
    }

    this->descriptors.push_back(descriptor);

    auto createFn =
        loader.symbol<ModuleSystem::createModuleFn>("create_module");
    if (createFn == nullptr) {
      Logging::fatal(
          std::format("create_module function not found at {}", name));
      std::exit(1);
    }

    auto destroyFn =
        loader.symbol<ModuleSystem::destroyModuleFn>("destroy_module");
    if (destroyFn == nullptr) {
      Logging::fatal(
          std::format("destroy_module function not found at {}", name));
      std::exit(1);
    }

    auto *module = createFn(services);
    auto mup = module_uptr{module, destroyFn};

    this->loaded_modules.push_back(std::move(mup));
  }
}
}  // namespace Cuprum::ModuleSystem::Manager
