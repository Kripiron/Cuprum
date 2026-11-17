export module cuprum.module_system.manager;

namespace Cuprum::ModuleSystem::Manager {
  class ModuleManager {
    public:
      ModuleManager();
      ~ModuleManager();

      ModuleManager(const ModuleManager&) = delete;
      ModuleManager& operator=(const ModuleManager&) = delete;

      void load_library();
  };
};
