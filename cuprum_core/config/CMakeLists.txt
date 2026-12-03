project("cuprum-core-config")

include(FetchContent)

fetchcontent_declare(
        tomlplusplus
        GIT_REPOSITORY https://github.com/marzer/tomlplusplus.git
        GIT_PROGRESS TRUE
)
fetchcontent_makeavailable(tomlplusplus)

add_library("cuprum-core-config" STATIC)
target_link_libraries(cuprum-core-config PRIVATE tomlplusplus_modules)
target_sources(cuprum-core-config PUBLIC
  FILE_SET cuprum_core_config_interface TYPE CXX_MODULES
  FILES
  interface/Config.ixx
)
target_compile_features(cuprum-core-config PUBLIC cxx_std_26)
set_target_properties(cuprum-core-config
  PROPERTIES CXX_MODULE_STD ON CXX_SCAN_FOR_MODULES ON)
