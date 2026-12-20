#include <simdjson.h>
#include <filesystem>
#include <ios>


import cuprum.utils.types;
import std.compat;

using Cuprum::Utils::Types::used_char;


#ifdef __cpp_impl_reflection
constexpr const used_char protocol_data[] = {
  #embed "protocol.json"
  , 0
};

constexpr auto protocol_json = simdjson::compile_time::parse_json<protocol_data>();

contexpr auto parse() { return protocol_json; }

#else

auto parse() -> simdjson::ondemand::document {
  simdjson::ondemand::parser parser;
  auto json {simdjson::padded_string::load("protocol.json")};
  simdjson::ondemand::document doc{parser.iterate(json)};
  return doc;
}

auto interpret_clientbound(std::unique_ptr<simdjson::ondemand::document> doc) -> std::string {
  
}

auto interpret_serverbound(std::unique_ptr<simdjson::ondemand::document> doc) -> std::string {}

auto gen(simdjson::ondemand::document doc) -> bool {
  auto dir {std::filesystem::path{"generated"}}; 

  if (!std::filesystem::exists(dir)) {
    std::filesystem::create_directory(dir);
  }

  if (!std::filesystem::is_directory(dir)) {
    char answer;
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

  file << std::format("namespace Clientbound {{\n{}\n}} // namespace Clientbound\n", interpret_clientbound());
  file << std::format("namespace Serverbound {{\n{}\n}} // namespace Serverbound\n", interpret_serverbound());

  file << "}; // namespace Cuprum::Protocol::Generated";
  
  file.close();
  
  return true;
}

#endif

auto main() -> int {
  auto parsed_ = parse();

  if (!gen(std::move(parsed_))) return 1;
  
  return 0;
}
