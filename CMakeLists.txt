cmake_minimum_required(VERSION 4.5)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(Cuprum)
add_subdirectory(cuprum_core build)
if(RUST_ENABLED)
  include(FetchContent)
  FetchContent_Declare(
    Corrosion GIT_REPOSITORY https://github.com/corrosion-rs/corrosion.git)
  FetchContent_MakeAvailable(Corrosion)
  corrosion_import_crate(MANIFEST_PATH cuprum_net/Cargo.toml)
  corrosion_import_crate(MANIFEST_PATH cuprum_auth/Cargo.toml)
endif()
