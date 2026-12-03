project("cuprum-core-logging")

add_library("cuprum-core-logging" STATIC)
target_link_libraries(cuprum-core-logging PRIVATE
  cuprum-core-utils
)
target_sources(cuprum-core-logging PUBLIC
  FILE_SET cuprum_core_logging_interface TYPE CXX_MODULES
  FILES
  interface/Logger.ixx
)
target_compile_features(cuprum-core-logging PUBLIC cxx_std_26)
set_target_properties(cuprum-core-logging
  PROPERTIES CXX_MODULE_STD ON CXX_SCAN_FOR_MODULES ON)
