#include <simdjson.h>
#include "simdjson/dom/element.h"

import cuprum.utils.types;
import std.compat;

using Cuprum::Utils::Types::used_char;

auto strict_homogeneous_type(simdjson::dom::array arr) -> std::optional<simdjson::dom::element_type> {
    auto iter = arr.begin();
    if (iter == arr.end()) { return std::nullopt; }

    const simdjson::dom::element_type expected = (*iter).type();
    for (++iter; iter != arr.end(); ++iter) {
        if ((*iter).type() != expected) { return std::nullopt; }
    }
    return expected;
}

auto gen_structs(simdjson::dom::element elem,  std::string& res) -> void {
  for (auto [key, value] : elem.get_object()) {
      switch (value.type()) {
        case simdjson::dom::element_type::STRING: res += std::format("\tconstexpr std::string_view {} {{ {} }};\n", key, *value.get_string()); break;
        case simdjson::dom::element_type::BIGINT: res += std::format("\tconstexpr std::string_view {} {{ {} }};\n", key, *value.get_bigint()); break;
        case simdjson::dom::element_type::NULL_VALUE: res += std::format("\tconstexpr auto {} {{ NullVal }};\n", key); break;
        case simdjson::dom::element_type::ARRAY: {
                                                   auto arr = value.get_array().value();
                                                   auto type_wraped = strict_homogeneous_type(arr);
                                                   if (!type_wraped.has_value()) { std::println("Code generation are failed: founded array are not homogeneous."); }
                                                   auto type = *type_wraped;
                                                   res += std::format("\tconstexpr std::array<{}, {}> {} {{",  type, arr.size(), key);

                                                   for (auto element : arr) {
                                                       res += std::format("{}, ", element.get(type));
                                                   }
                                                   res += "};\n";
                                                   break;
                                                 }
      case simdjson::dom::element_type::BOOL: res += std::format("\tconstexpr bool {} {{ {} }};", key, *value.get_bool()); break;
      case simdjson::dom::element_type::INT64: res += std::format("\tconstexpr std::int64_t {} {{ {} }};", key, *value.get_int64()); break;
      case simdjson::dom::element_type::UINT64: res += std::format("\tconstexpr std::uint64_t {} {{ {} }};", key, *value.get_uint64()); break;
      case simdjson::dom::element_type::DOUBLE: res += std::format("\tconstexpr double {} {{ {} }};", key, *value.get_double()); break;
      case simdjson::dom::element_type::OBJECT: res += std::format("\tstruct {} {{\n", key); gen_structs(value, res); res+="};\n";
    }
  }
}

auto interpret_clientbound(simdjson::dom::element elem) -> std::string {
    std::string res;
     
    auto child = elem.at_key("clientbound");

    gen_structs(child, res);

    return res;
}

auto interpret_serverbound(simdjson::dom::element elem) -> std::string {
  std::string res;

  auto child = elem.at_key("serverbound");

  gen_structs(child, res);

  return res;
}

auto gen(simdjson::dom::element root) -> bool {
  auto dir {std::filesystem::path{"generated"}}; 

  if (!std::filesystem::exists(dir)) {
    std::filesystem::create_directory(dir);
  }

  if (!std::filesystem::is_directory(dir)) {
    char answer {0};
    for(;;) {
      std::println("Generated is file! Can i delete this(y/n):");
      std::cin >> answer;
      if (answer == 'n' || answer == 'N') { return false; }
      if (answer == 'y' || answer == 'Y') { break; }
    }
    std::filesystem::remove(dir);
  }

 
  auto file {std::ofstream{}};

  file.open(dir / "generated_protocol.ixx", std::ofstream::out | std::ofstream::trunc);

  if (!file.is_open()) { std::println(std::cerr, "Cannot open file."); }

  file << "//! AUTO-GENERATED, PLEASE DONT TOUCH THIS FILE.\nexport module cuprum.protocol:generated;\nexport namespace Cuprum::Protocol::Generated {\n";

  file << "struct NullVal {};";

  for (auto [key, value] : root.get_object()) {
    for (auto [key_child, value_child] : value.get_object()) {
      file << std::format("namespace {}::{}::Clientbound {{\n{}\n}} // namespace Clientbound\n", key, key_child, interpret_clientbound(value_child));
      file << std::format("namespace {}::{}::Serverbound {{\n{}\n}} // namespace Serverbound\n", key, key_child, interpret_serverbound(value_child));
    }
  }
  file << "}; // namespace Cuprum::Protocol::Generated";
  
  file.close();
  
  return true;
}

auto main() -> int {
  auto parser { simdjson::dom::parser{} };

  auto root = parser.load("protocol.json");

  if (!gen(root)) { return 1; }
  
  return 0;
}
