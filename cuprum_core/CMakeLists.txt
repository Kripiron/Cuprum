project("CuprumCore" VERSION 1.0.0.0)

find_package(Threads REQUIRED)
find_package(doctest)

set(TOMLPLUSPLUS_BUILD_MODULES ON)

include(CheckCXXCompilerFlag)

# Оставим место под MSVC(я надеюсь они выкатят эту фичу как можно раньше...)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if((CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_GREATER_EQUAL 16)
  OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  set(REFLECTION_FLAG "-freflection")
endif()

message("REFLECTION FLAG: " ${REFLECTION_FLAG})

if(REFLECTION_FLAG)
  set(CMAKE_REQUIRED_FLAGS "-std=c++26 ${REFLECTION_FLAG}")
  message("Flag found, trying to compile test program")
  check_cxx_source_compiles("
    #if !defined(__cpp_impl_reflection) || __cpp_impl_reflection < 202506L
    #error Reflection not available
    #endif
    int main() { return 0; }
  " HAS_CXX_REFLECTION)
  unset(CXX_REQUIRED_FLAGS)
endif()

if(HAS_CXX_REFLECTION)
  add_compile_options(${REFLECTION_FLAG})
  add_compile_definitions(REFLECTION)
  message("HAS_CXX_REFLECTION: " ${HAS_CXX_REFLECTION})
endif()

message("TEST RESULT(HAS_CXX_REFLECTION VAR: " ${HAS_CXX_REFLECTION})

include(FetchContent)

fetchcontent_declare(
  simdjson
  GIT_REPOSITORY https://github.com/simdjson/simdjson.git
  GIT_PROGRESS TRUE
)

if(!HAS_CXX_REFLECTION)
  fetchcontent_declare(
    magic_enum
    GIT_REPOSITORY https://github.com/Neargye/magic_enum.git
    GIT_PROGRESS TRUE
  )
endif()

set(SIMDJSON_STATIC_REFLECTION_MODE "AUTO" CACHE STRING
    "C++26 static reflection: AUTO (use it when the compiler supports it), ON (force, adds -std=c++26 -freflection), OFF (never)")

fetchcontent_makeavailable(simdjson)

# fetchcontent_declare(
#         entt
#         GIT_REPOSITORY https://github.com/skypjack/entt.git
#         GIT_TAG main
#         GIT_PROGRESS TRUE
# )
# fetchcontent_makeavailable(entt)

add_subdirectory(config)
add_subdirectory(utils)
add_subdirectory(logging)
add_subdirectory(module_system)
add_subdirectory(data)
add_subdirectory(protocol)

set(LINK_LIBRARIES
        Threads::Threads
        simdjson::simdjson
        # EnTT::EnTT
        cuprum-core-config
        cuprum-core-utils
        cuprum-core-logging
        cuprum-core-module_system
        cuprum-core-protocol
        )

add_executable(Cuprum
        src/main.cxx
      )
target_compile_features(Cuprum PUBLIC cxx_std_26)
#target_sources(Cuprum PUBLIC FILE_SET modules TYPE CXX_MODULES BASE_DIRS interface FILES
#        interface/Config.ixx
#        interface/utils/Protocol.ixx
#        interface/utils/String.ixx
#        interface/utils/protocol/JsonGenerator.ixx
#        interface/utils/DynamicLoader.ixx
#        interface/utils/Types.ixx
#        interface/module_system/Module.ixx
#        interface/module_system/Manager.ixx
#        interface/utils/Logger.ixx
#      )
target_link_libraries(Cuprum PUBLIC ${LINK_LIBRARIES})
set_target_properties(Cuprum PROPERTIES CXX_MODULE_STD ON CXX_SCAN_FOR_MODULES ON)

if(${COMPILE_TESTS})
  find_package(doctest)

  add_executable(Cuprum-Core-Test
    tests/Config.cxx)
  # target_sources(Cuprum-Core-Test PRIVATE FILE_SET internal_modules TYPE CXX_MODULES FILES interface/utils/Protocol.ixx)
  target_compile_features(Cuprum-Core-Test PUBLIC cxx_std_26)
  target_link_libraries(Cuprum-Core-Test PUBLIC ${LINK_LIBRARIES} doctest::doctest)

endif()

# add_custom_target(copy_compile_commands
#         DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/compile_commands.json)
# add_custom_command(
#         TARGET copy_compile_commands
#         PRE_BUILD
#         COMMAND ${CMAKE_COMMAND} -E copy_if_different
#         ${CMAKE_CURRENT_BINARY_DIR}/compile_commands.json
#         ${CMAKE_CURRENT_SOURCE_DIR}/compile_commands.json
# )
