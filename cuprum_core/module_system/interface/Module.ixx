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

export module cuprum.module_system.mod;

import std;

namespace Cuprum::ModuleSystem {
export struct ApiVersionType {
  std::uint32_t major;
  std::uint32_t minor;
  //! Min major version supported
  std::uint32_t min_api_ver;
};

export constexpr auto API_VERSION =
    ApiVersionType{.major = 1, .minor = 0, .min_api_ver = 1};

export enum log_level {  // NOLINT
  DEBUG = 0,
  INFO = 1,
  WARN = 2,
  ERROR = 3,
  FATAL = 4,
};

export struct ServerServices {
  void *self_;

  void (*log)(void *self_, std::uint8_t level, const char *msg);

  std::uint64_t (*now_ms)(void *self_);

  void (*emit_event)(void *self_, const char *topic, const void *data,
                     std::size_t size);
};

export struct ModuleDescriptor {
  std::uint32_t api_major;
  std::uint32_t api_minor;
  std::uint32_t api_minim;
  const char *name;
  const char *version;
};

//! Internal module API
export struct Module {  // NOLINT
  virtual ~Module() = default;

  virtual bool on_init() = 0;  // NOLINT because C-ABI compability
  virtual bool on_load() = 0;  // NOLINT because C-ABI compability
  virtual void on_unload() = 0;
  virtual void on_tick(double seconds) = 0;

  virtual void on_event(const char *topic, const void *data, std::size_t size) {
  }
};

export using module_t = Module;
export using module_ptr = module_t *;
export using module_uptr = std::unique_ptr<module_t, void (*)(module_ptr)>;
// export using module_sptr = std::shared_ptr<module_t, void (*)(module_ptr)>;

export using services_t = ServerServices;
export using services_ptr = services_t *;
export using services_uptr = std::unique_ptr<services_t>;
export using services_sptr = std::shared_ptr<services_t>;

export using descriptor_t = ModuleDescriptor;
export using descriptor_ptr = descriptor_t *;
export using descriptor_uptr = std::unique_ptr<descriptor_t>;
export using descriptor_sptr = std::shared_ptr<descriptor_t>;

extern "C" {
export using descriptorFn = const descriptor_ptr (*)();
export using createModuleFn = module_ptr (*)(services_ptr);
export using destroyModuleFn = void (*)(module_ptr);
};
}  // namespace Cuprum::ModuleSystem

// export extern "C" {
//     constexpr const char* SYM_DESCRIPTOR = "module_descriptor";
//     constexpr const char* SYM_CREATE     = "module_create";
//     constexpr const char* SYM_DESTROY    = "module_destroy";
// }
