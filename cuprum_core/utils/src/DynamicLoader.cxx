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

module;

#ifdef _WIN32
#include <windows.h>
#else
#include <dlfcn.h>
#endif

module cuprum.utils.dynamic_loader;
namespace Cuprum::Utils::DynamicLoader {
#ifdef _WIN32
DynamicLibrary::DynamicLibrary(const std::filesystem::path &path) {
  handle_ = LoadLibraryW(path.wstring().c_str());
  if (handle_ == nullptr) {
    win_error_ = static_cast<std::string>(
        std::format("LoadLibraryW failed, GetLastError: {}\npath: {}",
                    std::to_string(GetLastError()), path.string()));
  }
}

DynamicLibrary::DynamicLibrary(DynamicLibrary &&obj) noexcept
    : handle_(obj.handle_), win_error_(std::move(obj.win_error_)) {
  obj.handle_ = nullptr;
}

auto DynamicLibrary::operator=(DynamicLibrary &&obj) noexcept
    -> DynamicLibrary & {
  if (this != &obj) {
    close();
    handle_ = obj.handle_;
    win_error_ = std::move(obj.win_error_);
    obj.handle_ = nullptr;
  }
  return *this;
}

DynamicLibrary::~DynamicLibrary() { close(); }

void DynamicLibrary::close() noexcept {
  if (handle_ != nullptr) {
    FreeLibrary(static_cast<HMODULE>(handle_));
    handle_ = nullptr;
  }
}

auto DynamicLibrary::raw_symbol(const char *name) const noexcept -> void * {
  return reinterpret_cast<void *>(  // NOLINT
      GetProcAddress(static_cast<HMODULE>(handle_), name));
}

auto DynamicLibrary::last_error() const -> std::string { return win_error_; }

#else
DynamicLibrary::DynamicLibrary(const std::filesystem::path &path)
    : handle_(dlopen(path.c_str(), RTLD_NOW | RTLD_LOCAL)) {}

DynamicLibrary::DynamicLibrary(DynamicLibrary &&obj) noexcept
    : handle_(obj.handle_) {
  obj.handle_ = nullptr;
}

auto DynamicLibrary::operator=(DynamicLibrary &&lib) noexcept
    -> DynamicLibrary & {
  if (this != &lib) {
    close();
    handle_ = lib.handle_;
    lib.handle_ = nullptr;
  }
  return *this;
}

DynamicLibrary::~DynamicLibrary() { close(); }

void DynamicLibrary::close() noexcept {
  if (handle_) {
    dlclose(handle_);
    handle_ = nullptr;
  }
}

auto DynamicLibrary::raw_symbol(const char *name) const noexcept -> void * {
  return dlsym(handle_, name);
}

auto DynamicLibrary::last_error() const -> std::string {
  const char *err = dlerror();  // NOLINT(concurrency-mt-unsafe)
  return err ? std::string(err) : std::string();
}
#endif
}  // namespace Cuprum::Utils::DynamicLoader
