project("CuprumCore" VERSION 1.0.0.0)

find_package(Threads REQUIRED)
find_package(doctest)

#set(CMAKE_CXX_STANDARD 20)

set(TOMLPLUSPLUS_BUILD_MODULES ON)


include(CheckCXXCompilerFlag)
set(CMAKE_REQUIRED_FLAGS "-std=gnu++26")
check_cxx_compiler_flag("-freflection" HAS_CXX_REFLECTION)
unset(CMAKE_REQUIRED_FLAGS)

if(HAS_CXX_REFLECTION)
    add_compile_options($<$<COMPILE_LANGUAGE:CXX>:-freflection>)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -freflection")
  endif()


find_package(doctest)

include(FetchContent)

fetchcontent_declare(
        tomlplusplus
        GIT_REPOSITORY https://github.com/marzer/tomlplusplus.git
        GIT_PROGRESS TRUE
)
fetchcontent_makeavailable(tomlplusplus)


fetchcontent_declare(
  simdjson
  GIT_REPOSITORY https://github.com/simdjson/simdjson.git
  GIT_PROGRESS TRUE
)

set(SIMDJSON_STATIC_REFLECTION_MODE "AUTO" CACHE STRING
    "C++26 static reflection: AUTO (use it when the compiler supports it), ON (force, adds -std=c++26 -freflection), OFF (never)")

  fetchcontent_makeavailable(simdjson)

fetchcontent_declare(
        entt
        GIT_REPOSITORY https://github.com/skypjack/entt.git
        GIT_TAG main
        GIT_PROGRESS TRUE
)
fetchcontent_makeavailable(entt)

set(LINK_LIBRARIES
        Threads::Threads
        tomlplusplus_modules
        simdjson::simdjson
        EnTT::EnTT
        )

add_executable(Cuprum
        src/main.cxx
        src/utils/Protocol.cxx
        src/utils/DynamicLoader.cxx
        src/module_system/Manager.cxx
      )
target_compile_features(Cuprum PUBLIC cxx_std_26)
target_sources(Cuprum PUBLIC FILE_SET modules TYPE CXX_MODULES BASE_DIRS interface FILES
        interface/Config.ixx
        interface/utils/Protocol.ixx
        interface/utils/String.ixx
        interface/utils/protocol/JsonGenerator.ixx
        interface/utils/DynamicLoader.ixx
        interface/utils/Types.ixx
        interface/module_system/Module.ixx
        interface/module_system/Manager.ixx
        interface/utils/Logger.ixx
      )
target_compile_options(Cuprum PUBLIC -g -O0 $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<BOOL:${HAS_CXX_REFLECTION}>>:-freflection>)
target_link_libraries(Cuprum PUBLIC ${LINK_LIBRARIES})
set_target_properties(Cuprum PROPERTIES CXX_MODULE_STD ON CXX_SCAN_FOR_MODULES ON)

add_executable(Cuprum-Core-Test
        tests/Protocol.cxx)
target_sources(Cuprum-Core-Test PRIVATE FILE_SET internal_modules TYPE CXX_MODULES FILES interface/utils/Protocol.ixx)
target_compile_features(Cuprum-Core-Test PUBLIC cxx_std_26)
target_link_libraries(Cuprum-Core-Test PUBLIC ${LINK_LIBRARIES} doctest::doctest)

add_custom_target(copy_compile_commands
        DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/compile_commands.json)
add_custom_command(
        TARGET copy_compile_commands
        PRE_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_CURRENT_BINARY_DIR}/compile_commands.json
        ${CMAKE_CURRENT_SOURCE_DIR}/compile_commands.json
)
