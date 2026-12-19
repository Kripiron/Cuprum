#include <simdjson.h>
import cuprum.utils.types;
import std;

using Cuprum::Utils::Types::used_str_view;

constexpr auto emit_direct(const simdjson::dom::object &obj, used_str_view dir, used_str_view enum_, std::ostream &out) {
  simdjson::dom::object dir_obj;
  if (auto err = obj[dir].get(dir_obj)) {
    std::println(std::cerr, "Datagen faulted: {}: {}", dir, err);
    return; 
  }
}

auto main() -> int {
  return 0;
}
