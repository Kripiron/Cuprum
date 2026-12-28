project("cuprum-core-datagen")

add_executable(cuprum-core-datagen src/gen_id.cxx)
target_compile_features(cuprum-core-datagen PUBLIC cxx_std_26)
target_link_libraries(cuprum-core-datagen PRIVATE 
  simdjson::simdjson cuprum-core-utils)
target_compile_options(cuprum-core-datagen PRIVATE 
  $<$<CXX_COMPILER_ID:GNU>:-fno-rtti -fno-exceptions> 
  $<$<CXX_COMPILER_ID:CLANG>:-fno-rtti -fno-exceptions> 
  $<$<CXX_COMPILER_ID:MSVC>:/GR->)
set_target_properties(cuprum-core-datagen PROPERTIES CXX_SCAN_FOR_MODULES ON)
