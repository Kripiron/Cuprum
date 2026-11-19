export module cuprum.utils.logger;

import std;

namespace Cuprum::Utils {
constexpr std::string_view core = "[Core]"; // NOLINT
export enum class LogLevel : std::uint8_t { DEBUG, INFO, WARN, ERROR, FATAL };
export auto debug(std::string_view msg, std::string_view mod = core) -> void {
  std::println("(DEBUG)[{}]: {}", mod, msg);
}
export auto info(std::string_view msg, std::string_view mod = core) -> void {
  std::println("(INFO)[{}]: {}", mod, msg);
}
export auto warn(std::string_view msg, std::string_view mod = core) -> void {
  std::println("(WARN)[{}]: {}", mod, msg);
}
export auto error(std::string_view msg, std::string_view mod = core) -> void {
  std::println("(ERROR)[{}]: {}", mod, msg);
}
export auto fatal(std::string_view msg, std::string_view mod = core) -> void {
  std::println("(FATAL)[{}]: {}", mod, msg);
}
export auto log(std::string_view msg, LogLevel level = LogLevel::INFO) {
  switch (level) {
  case LogLevel::DEBUG:
    debug(msg);
    break;
  case LogLevel::INFO:
    info(msg);
    break;
  case LogLevel::WARN:
    warn(msg);
    break;
  case LogLevel::ERROR:
    error(msg);
    break;
  case LogLevel::FATAL:
    fatal(msg);
    break;
  }
}
} // namespace Cuprum::Utils