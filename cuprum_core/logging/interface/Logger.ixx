export module cuprum.logging;

import std;
import cuprum.utils.types;

namespace Cuprum::Logging {
constexpr std::string_view core = "Core";  // NOLINT
export enum class LogLevel : std::uint8_t { DEBUG, INFO, WARN, ERROR, FATAL };

export auto log(std::string_view msg, std::string_view mod = core,
                LogLevel level = LogLevel::INFO) {
  std::println("({})[{}]: {}", Utils::Types::enum_to_string(level), mod, msg);
}

export auto debug(std::string_view msg, std::string_view mod = core) -> void {
  log(msg, mod, LogLevel::DEBUG);
}
export auto info(std::string_view msg, std::string_view mod = core) -> void {
  log(msg, mod);
}
export auto warn(std::string_view msg, std::string_view mod = core) -> void {
  log(msg, mod, LogLevel::WARN);
}
export auto error(std::string_view msg, std::string_view mod = core) -> void {
  log(msg, mod, LogLevel::ERROR);
}
export auto fatal(std::string_view msg, std::string_view mod = core) -> void {
  log(msg, mod, LogLevel::FATAL);
}
}  // namespace Cuprum::Logging
