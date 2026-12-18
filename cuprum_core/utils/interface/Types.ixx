// 2-Clause BSD(FreeBSD) License
//
// Copyright (c) 2026 kripiron.
// Redistribution and use in source and binary forms, with or without
// modification, are permitted provided that the following conditions are met:
//
// 1. Redistributions of source code must retain the above copyright notice,
// this list of conditions and the following disclaimer.
//
// 2. Redistributions in binary form must reproduce the above copyright notice,
// this list of conditions and the following disclaimer in the documentation
// and/or other materials provided with the distribution.
//
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS “AS IS”
// AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
// IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
// ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
// LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
// CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
// SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
// INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
// CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
// ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
// POSSIBILITY OF SUCH DAMAGE.
//
//

export module cuprum.utils.types;

import std;

#if !defined(__cpp_impl_reflection) || !defined(REFLECTION)
import magic_enum;
#endif

namespace Cuprum::Utils::Types {
#if defined(__cpp_impl_reflection) || defined(REFLECTION)
export template <typename E>
  requires std::is_enum_v<E>
constexpr std::string_view enum_to_string(E value) {
  template for (constexpr auto e :
                std::define_static_array(std::meta::enumerators_of(^^E))) {
    if (value == [:e:]) {
      return std::meta::identifier_of(e);
    }
  }
  return "<unknown>";
}

export template <typename T>
consteval std::string_view type_to_string() {
  return std::meta::display_string_of(^^T)
}

#else
export template <typename E>
  requires std::is_enum_v<E>
constexpr auto enum_to_string(E value) -> std::string_view {
  return magic_enum::enum_name(value);
}

export template <typename T>
consteval std::string_view type_to_string() {
  constexpr std::string_view name =
      std::source_location::current().function_name();

#if defined(__clang__) || defined(__GNUC__)
  constexpr std::string_view prefix = "T = ";
  constexpr std::string_view suffix = "]";
#elif defined(_MSC_VER)
  constexpr std::string_view prefix = "TypeName<";
  constexpr std::string_view suffix = ">(void)";
#else
#error "Unsupported compiler"
#endif

  constexpr auto start = name.find(prefix) + prefix.size();
  constexpr auto end = name.rfind(suffix);
  return name.substr(start, end - start);
}
#endif
}  // namespace Cuprum::Utils::Types
