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

export module cuprum.utils.dynamic_loader;

import std;

namespace Cuprum::Utils::DynamicLoader {
export class DynamicLibrary {
public:
  DynamicLibrary() = default;
  explicit DynamicLibrary(const std::filesystem::path &path);
  ~DynamicLibrary();

  DynamicLibrary(const DynamicLibrary &) = delete;
  DynamicLibrary &operator=(const DynamicLibrary &) = delete;
  DynamicLibrary(DynamicLibrary &&) noexcept;
  DynamicLibrary &operator=(DynamicLibrary &&) noexcept;

  [[nodiscard]] auto is_open() const noexcept -> bool {
    return handle_ != nullptr;
  }
  void close() noexcept;

  [[nodiscard]] auto raw_symbol(const char *name) const noexcept -> void *;

  template <typename Fn> auto symbol(const char *name) const noexcept -> Fn {
    return reinterpret_cast<Fn>(raw_symbol(name));
  }

  [[nodiscard]] auto last_error() const -> std::string;

private:
  void *handle_ = nullptr;
#ifdef _WIN32
  std::string win_error_;
#endif
};
} // namespace Cuprum::Utils::DynamicLoader
