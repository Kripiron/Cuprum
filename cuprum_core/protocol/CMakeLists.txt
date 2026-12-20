project("cuprum-core-protocol")

add_library("cuprum-core-protocol" STATIC)
target_link_libraries(cuprum-core-protocol PRIVATE
  cuprum-core-config
  cuprum-core-logging
  cuprum-core-utils
)
target_sources(cuprum-core-protocol PRIVATE src/Protocol.cxx)
target_sources(cuprum-core-protocol PUBLIC
  FILE_SET cuprum_core_protocol_interface TYPE CXX_MODULES
  FILES
  interface/Protocol.ixx
  interface/String.ixx
  interface/JsonGenerator.ixx
)
target_compile_features(cuprum-core-protocol PUBLIC cxx_std_26)
set_target_properties(cuprum-core-protocol
  PROPERTIES CXX_MODULE_STD ON CXX_SCAN_FOR_MODULES ON)
