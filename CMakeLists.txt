cmake_minimum_required(VERSION 4.3)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "f35a9ac6-8463-4d38-8eec-5d6008153e7d")

project(Cuprum)
add_subdirectory(cuprum_core build)
if(RUST_ENABLED)
  include(FetchContent)
  FetchContent_Declare(
    Corrosion
    GIT_REPOSITORY https://github.com/corrosion-rs/corrosion.git
  )
  FetchContent_MakeAvailable(Corrosion)
  corrosion_import_crate(MANIFEST_PATH cuprum_net/Cargo.toml)
  corrosion_import_crate(MANIFEST_PATH cuprum_auth/Cargo.toml)
endif()
