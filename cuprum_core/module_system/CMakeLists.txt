project("cuprum-core-module_system")

add_library("cuprum-core-module_system" STATIC)
target_link_libraries(cuprum-core-module_system PRIVATE
  cuprum-core-utils
  cuprum-core-config
  cuprum-core-logging
)
target_sources(cuprum-core-module_system PRIVATE src/Manager.cxx)
target_sources(cuprum-core-module_system PUBLIC
  FILE_SET cuprum_core_module_system_interface TYPE CXX_MODULES
  FILES
  interface/Manager.ixx
  interface/Module.ixx
)
target_compile_features(cuprum-core-module_system PUBLIC cxx_std_26)
set_target_properties(cuprum-core-module_system
  PROPERTIES CXX_MODULE_STD ON CXX_SCAN_FOR_MODULES ON)
