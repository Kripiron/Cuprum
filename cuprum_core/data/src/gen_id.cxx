import cuprum.utils.types;
import std.compat;

#include <algorithm>

#include "simdjson.h"

using Cuprum::Utils::Types::used_char;
using Cuprum::Utils::Types::used_str;

auto strict_homogeneous_type(simdjson::dom::array arr) -> std::optional<simdjson::dom::element_type> {
    auto iter = arr.begin();
    if (iter == arr.end()) { return std::nullopt; }

    const simdjson::dom::element_type expected = (*iter).type();
    for (++iter; iter != arr.end(); ++iter) {
        if ((*iter).type() != expected) { return std::nullopt; }
    }
    return expected;
}

constexpr auto typed(simdjson::dom::element_type type) -> std::expected<std::string, int> {
  switch (type) {
        case simdjson::dom::element_type::STRING:
        case simdjson::dom::element_type::BIGINT: return "std::string_view";
        case simdjson::dom::element_type::NULL_VALUE: return "NullVal";
      case simdjson::dom::element_type::BOOL: return "bool";
      case simdjson::dom::element_type::INT64: return "std::int64_t";
      case simdjson::dom::element_type::UINT64: return "std::uint64_t";
      case simdjson::dom::element_type::DOUBLE: return "double";
      default: return std::unexpected{ 2 };
    }

}

auto gen_structs(simdjson::dom::element elem,  std::string& res) -> void{
  for (auto [key, value] : elem.get_object()) {
      switch (value.type()) {
        case simdjson::dom::element_type::STRING: res += std::format("\tstatic constexpr std::string_view {} {{ {} }};\n", key, *value.get_string()); break;
        case simdjson::dom::element_type::BIGINT: res += std::format("\tstatic constexpr std::string_view {} {{ {} }};\n", key, *value.get_bigint()); break;
        case simdjson::dom::element_type::NULL_VALUE: res += std::format("\tstatic constexpr auto {} {{ NullVal }};\n", key); break;
        case simdjson::dom::element_type::ARRAY: {
                                                   auto arr { value.get_array().value() };
                                                   auto type_wraped { strict_homogeneous_type(arr) };
                                                   if (!type_wraped.has_value()) { std::println("Code generation are failed: founded array are not homogeneous."); std::exit(1); }
                                                   auto type {*type_wraped};
                                                   auto typeed {typed(type)};
                                                   if (!typeed.has_value()) { std::println("Code generation are failed: array type invalid."); std::exit(2); }
                                                   res += std::format("\tstatic constexpr std::array<{}, {}> {} {{",  *typeed, arr.size(), key);

                                                   for (auto element : arr) {
                                                       res += std::format("{}, ", [&](){
    switch (type) {
        case simdjson::dom::element_type::INT64:
            return std::format("{}", *element.get_int64());
        case simdjson::dom::element_type::UINT64:
            return std::format("{}", *element.get_uint64());
        case simdjson::dom::element_type::DOUBLE:
            return std::format("{}", *element.get_double());
        case simdjson::dom::element_type::BOOL:
            return *element.get_bool() ? std::string { "true" } : std::string { "false" };
        case simdjson::dom::element_type::STRING: {
            std::string_view sv = *element.get_string();
            std::string out;
            out.reserve(sv.size() + 2);
            out += '"';
            for (char c : sv) {
                switch (c) {
                    case '\\': out += "\\\\"; break;
                    case '"':  out += "\\\""; break;
                    case '\n': out += "\\n";  break;
                    case '\r': out += "\\r";  break;
                    case '\t': out += "\\t";  break;
                    default:
                        if (static_cast<unsigned char>(c) < 0x20)
                            out += std::format("\\x{:02x}", static_cast<unsigned char>(c));
                        else
                            out += c;
                }
            }
            out += '"';
            return out;
        }
        case simdjson::dom::element_type::NULL_VALUE:
            return std::string { "nullptr"};
        default:
            std::exit(2);
    }
                                                             }());
                                                   }
                                                   res += "};\n";
                                                   break;
                                                 }
      case simdjson::dom::element_type::BOOL: res += std::format("\tstatic constexpr bool {} {{ {} }};", key, *value.get_bool()); break;
      case simdjson::dom::element_type::INT64: res += std::format("\tstatic constexpr std::int64_t {} {{ {} }};", key, *value.get_int64()); break;
      case simdjson::dom::element_type::UINT64: res += std::format("\tstatic constexpr std::uint64_t {} {{ {} }};", key, *value.get_uint64()); break;
      case simdjson::dom::element_type::DOUBLE: res += std::format("\tstatic constexpr double {} {{ {} }};", key, *value.get_double()); break;
      case simdjson::dom::element_type::OBJECT: std::string replaced = key
                                                | std::views::transform([](char c){ return c == '/' ? '_' : c; })
                                                | std::ranges::to<std::string>();
                                                auto delim = replaced.find(':');
                                                if (delim == std::string::npos) { 
                                                  res+=std::format("\tstruct {} {{\n", replaced);
                                                  gen_structs(value, res);
                                                  res+="};";
                                                  break;
                                                }
                                                auto [space, structure]  = std::pair{ replaced.substr(0, delim), replaced.substr(delim + std::string(":").size()) };
                                                res += std::format("\tnamespace {} {{\n\tstruct {} {{\n", space, structure, space); 
                                                gen_structs(value, res); 
                                                res+=std::format("}};\n}} // namespace {}\n", space);
                                                
    }
  };
};

auto interpret_clientbound(simdjson::dom::element elem) -> std::string {
    std::string res;

    auto ress = elem["clientbound"];
    if (ress.error() != simdjson::SUCCESS) return "\n";

    auto child = elem.at_key("clientbound");

    gen_structs(child, res);

    return res;
}

auto interpret_serverbound(simdjson::dom::element elem) -> std::string {
  std::string res;

  auto ress = elem["serverbound"];
  if (ress.error() != simdjson::SUCCESS) return "\n";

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

  file << "//! AUTO-GENERATED, PLEASE DONT TOUCH THIS FILE.\nexport module cuprum.protocol:generated;\nimport std;\nexport namespace Cuprum::Protocol::Generated {\n";

  file << "struct NullVal {};\n";

  for (auto [key, value] : root.get_object()) {
      std::cout << key << " " << " val: " << value;
      file << std::format("namespace {}::Clientbound {{\n{}\n}} // namespace Clientbound\n", key, interpret_clientbound(value));
      file << std::format("namespace {}::Serverbound {{\n{}\n}} // namespace Serverbound\n", key, interpret_serverbound(value));
  }
  file << "}; // namespace Cuprum::Protocol::Generated";
  
  file.close();
  
  return true;
}

auto main() -> int {
  auto parser { simdjson::dom::parser{} };

  auto root = parser.load("packets.json");

  if (!gen(root)) { return 1; }
  
  return 0;
}
