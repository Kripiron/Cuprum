project("CuprumCore" VERSION 1.0.0.0)

find_package(Threads REQUIRED)
find_package(doctest)

set(CMAKE_CXX_STANDARD 20)



set(TOMLPLUSPLUS_BUILD_MODULES ON)
set(NLOHMANN_JSON_BUILD_MODULES ON)

include(FetchContent)

fetchcontent_declare(
        tomlplusplus
        GIT_REPOSITORY https://github.com/marzer/tomlplusplus.git
        GIT_PROGRESS TRUE
)
fetchcontent_makeavailable(tomlplusplus)

fetchcontent_declare(
        nlohmann_json
        GIT_REPOSITORY https:///github.com/nlohmann/json.git
        GIT_TAG develop
        GIT_PROGRESS TRUE
)
fetchcontent_makeavailable(nlohmann_json)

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
        nlohmann_json_modules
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
      target_compile_options(Cuprum PUBLIC -g -O0)
target_link_libraries(Cuprum PUBLIC ${LINK_LIBRARIES})
set_target_properties(Cuprum PROPERTIES CXX_MODULE_STD ON CXX_SCAN_FOR_MODULES ON)

# add_executable(Cuprum-Test
#         tests/NetConn.cxx
#         tests/Protocol.cxx
#         interface/protocol/Packet.ixx)
# target_compile_features(Cuprum PUBLIC cxx_std_26)
# set_target_properties(Cuprum PROPERTIES CXX_MODULE_STD ON)
# target_sources(Cuprum PUBLIC FILE_SET modules TYPE CXX_MODULES BASE_DIRS interface FILES
#         interface/NetConn.ixx
#         interface/Protocol.ixx)
# target_link_libraries(Cuprum PUBLIC ${LINK_LIBRARIES} doctest::doctest)

add_custom_target(copy_compile_commands
        DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/compile_commands.json)
add_custom_command(
        TARGET copy_compile_commands
        PRE_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_CURRENT_BINARY_DIR}/compile_commands.json
        ${CMAKE_CURRENT_SOURCE_DIR}/compile_commands.json
)
