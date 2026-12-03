project("cuprum-core-utils")

message("HAS_CXX_REFLECTION utils: " ${HAS_CXX_REFLECTION})

if(NOT ${HAS_CXX_REFLECTION})
  include(FetchContent)
  fetchcontent_declare(
    magic_enum
    GIT_REPOSITORY https://github.com/Neargye/magic_enum.git
    GIT_PROGRESS TRUE
  )
  set(MAGIC_ENUM_USE_MODULES ON)
  fetchcontent_makeavailable(magic_enum)
endif()

add_library("cuprum-core-utils" STATIC)
target_sources(cuprum-core-utils PRIVATE src/DynamicLoader.cxx)
target_sources(cuprum-core-utils PUBLIC FILE_SET cuprum_core_utils_interface
  TYPE CXX_MODULES FILES
  interface/DynamicLoader.ixx
  interface/Types.ixx
)
target_link_libraries(cuprum-core-utils PRIVATE magic_enum::magic_enum_module)
target_compile_features(cuprum-core-utils PUBLIC cxx_std_26)
set_target_properties(cuprum-core-utils
  PROPERTIES CXX_MODULE_STD ON CXX_SCAN_FOR_MODULES ON)
