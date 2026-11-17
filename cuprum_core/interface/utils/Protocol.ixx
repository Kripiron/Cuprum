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
#include <expected>
#define Enum_to_String(name)                                                   \
  constexpr auto name##_to_string(name verr) {                                 \
    for (auto [err, stringed] : name##_stringed)                               \
      if (err == verr)                                                         \
        return stringed;                                                       \
    using std::operator""sv;                                                   \
    return "Error"sv;                                                          \
  }

export module cuprum.utils.protocol;

import std;
import cuprum.config;
import cuprum.utils.string;

namespace Cuprum::Utils::Protocol {
export using varint_t = std::int32_t;
export using varlong_t = std::int64_t;
export using String = std::u8string;
export using UUID = std::array<std::uint64_t, 2>;
export using ByteArray = std::vector<std::byte>;
export struct Identifier {
  std::u8string namespace_;
  std::u8string name_;

  static constexpr auto from(String space, String name) -> Identifier {
    return {.namespace_ = space, .name_ = name};
  }

  static constexpr auto from(String str) -> Identifier {
    using std::operator""sv;
    Identifier id{}; // NOLINT

    for (auto worked = false;
         const auto substr : std::views::split(str, ":"sv)) {
      if (!worked) {
        worked = true;
        id.namespace_ = std::u8string_view(substr);
      } else {
        id.name_ = std::u8string_view(substr);
        break;
      }
    }

    return id;
  }

  constexpr auto parse(String str) {
    using std::operator""sv;
    for (auto worked = false;
         const auto substr : std::views::split(str, ":"sv)) {
      if (!worked) {
        worked = true;
        this->namespace_ = std::u8string_view(substr);
      } else {
        this->name_ = std::u8string_view(substr);
        break;
      }
    }
  }

  constexpr auto gen() -> String { return namespace_ + name_; }
};

export enum class ReadError : std::uint8_t {
  ConnectionClosed,
  Timeout,
  TransportFailure,
  MalformedVarInt,
  MalformedVarLong,
  MalformedEnum,
  MalformedString,
  PacketTooLarge,
  TruncatedPacket,
  UnknownPacketId,
  InvalidPacketData,
  UnsupportedProtocolVersion,
  UnsupportedPacket
};

export enum class WriteError : std::uint8_t {
  ConnectionClosed,
  TransportFailure,
  BufferOverflow,
};

export enum class PacketPoolType : std::uint8_t {
  Handshaking,
  StatusClient,
  StatusServer,
  LoginClient,
  LoginServer,
  ConfigurationClient,
  ConfigurationServer,
  PlayClient,
  PlayServer
};

export enum class VarIntError : std::uint8_t { TooBig, Incomplete };
export enum class VarLongError : std::uint8_t { TooBig, Incomplete };
export enum class StringError : std::uint8_t { EarlyEOF, InvalidUTF8 };

template <class T> using EnumStringPair = std::pair<T, std::string_view>;
template <class T, std::size_t N>
using EnumStringArr = std::array<EnumStringPair<T>, N>;

export constexpr EnumStringArr<VarIntError, 2> VarIntError_stringed = {
    EnumStringPair(VarIntError::TooBig, "TooBig"),
    EnumStringPair(VarIntError::Incomplete, "Incomplete")};

export Enum_to_String(VarIntError);

export constexpr EnumStringArr<VarLongError, 2> VarLongError_stringed = {
    EnumStringPair<VarLongError>(VarLongError::TooBig, "TooBig"),
    EnumStringPair<VarLongError>(VarLongError::Incomplete, "Incomplete")};

export Enum_to_String(VarLongError);

export constexpr EnumStringArr<StringError, 2> StringError_stringed = {
    EnumStringPair<StringError>(StringError::EarlyEOF, "EarlyEOF"),
    EnumStringPair<StringError>(StringError::InvalidUTF8, "InvalidUTF8")};

export Enum_to_String(StringError);

export template <typename T> class PrefixedArray {
public:
  PrefixedArray() = delete;
  PrefixedArray(PrefixedArray &&) noexcept = default;
  auto operator=(PrefixedArray &&) noexcept -> PrefixedArray & = default;
  PrefixedArray(const PrefixedArray &) = delete;
  auto operator=(const PrefixedArray &) -> PrefixedArray & = delete;
  ~PrefixedArray() = default;

  static auto init(varint_t length) -> PrefixedArray<T> {

    auto arr =
        length > 0 ? std::make_unique_for_overwrite<T[]>(length) : nullptr; // NOLINT(cppcoreguidelines-avoid-c-arrays, modernize-avoid-c-arrays)
    return from(length, arr);
  }

  // NOLINTNEXTLINE(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays)
  static auto from(varint_t length, std::unique_ptr<T[]> arr)
      -> PrefixedArray<T> {
    return {length, std::move(arr)};
  }

  static auto read(varint_t length,
                   std::invocable<T *, std::size_t> auto &&reader)
      -> PrefixedArray<T> {
    auto arr =
        length > 0 ? std::make_unique_for_overwrite<T[]>(length) : nullptr; // NOLINT(cppcoreguidelines-avoid-c-arrays, modernize-avoid-c-arrays)
    std::invoke(reader, arr.get(), static_cast<std::size_t>(length));
    return PrefixedArray(length, std::move(arr));
  }

  [[nodiscard]] auto size() const noexcept -> std::size_t { return length; }
  [[nodiscard]] auto empty() const noexcept -> bool { return length == 0; }

  [[nodiscard]] auto data() const noexcept -> const T * { return arr.get(); }

  [[nodiscard]] auto operator[](std::size_t idx) const noexcept -> const T & {
    return arr[idx];
  }

  [[nodiscard]] auto find(varint_t idx) const noexcept -> const T * {
    return idx < length ? arr.get() + idx : nullptr;
  }

  [[nodiscard]] auto as_span() const noexcept -> std::span<const T> {
    return {arr.get(), static_cast<std::size_t>(length)};
  }

  [[nodiscard]] auto begin() const noexcept -> const T * { return arr.get(); }
  [[nodiscard]] auto end() const noexcept -> const T * {
    return arr.get() + length;
  }

  [[nodiscard]] auto operator==(const PrefixedArray &other) const noexcept
      -> bool {
    return std::ranges::equal(as_span(), other.as_span());
  }

private:
  PrefixedArray(varint_t length, std::unique_ptr<T[]> arr) noexcept // NOLINT(cppcoreguidelines-avoid-c-arrays, modernize-avoid-c-arrays)
      : length(length), arr(std::move(arr)) {}

  varint_t length = 0;
  std::unique_ptr<T[]> arr; // NOLINT(cppcoreguidelines-avoid-c-arrays, modernize-avoid-c-arrays)
};

export enum class HandshakeNextState : std::uint8_t { Status, Login, Transfer };

export constexpr auto read_varint(std::span<std::byte> bytes)
    -> std::expected<std::pair<varint_t, std::uint8_t>, VarIntError> {
  std::uint8_t count = 0, offset = 0;
  std::uint32_t varint = 0;
  for (auto byte : bytes) {
    if (count >= 5)
      break;
    varint |= static_cast<varint_t>(std::to_integer<std::uint8_t>(byte) & 0x7F)
              << offset;

    if ((std::to_integer<std::uint8_t>(byte) & 0x80) == 0) {
      return std::pair<varint_t, std::uint8_t>(std::bit_cast<varint_t>(varint),
                                               count);
    }
    count++;
    offset += 7;
  }

  return std::unexpected(VarIntError::TooBig);
}

export constexpr auto read_varlong(std::span<std::byte> bytes)
    -> std::expected<varlong_t, VarLongError> {
  auto count = 0, offset = 0;
  auto varlong = varlong_t(0);
  for (auto byte : bytes) {
    if (count >= 10)
      return std::unexpected(VarLongError::TooBig);
    varlong |= static_cast<varint_t>(std::to_integer<std::uint8_t>(byte) & 0x7F)
               << offset;

    if ((std::to_integer<std::uint8_t>(byte) & 0x80) == 0) {
      return varlong;
    }
    count++;
    offset += 7;
  }

  return std::unexpected(VarLongError::Incomplete);
}

export constexpr auto read_string(std::span<std::byte> bytes)
    -> std::expected<std::pair<String, std::uint8_t>, StringError> {}

export constexpr auto write_varint(varint_t var) -> ByteArray {
  auto uvalue = std::bit_cast<varint_t>(var);

  ByteArray result;
  result.reserve(5);

  while (true) {
    auto byte = static_cast<std::byte>(uvalue & 0x7F);

    uvalue >>= 7;

    if (uvalue != 0) {
      byte |= static_cast<std::byte>(0x80);
    }

    result.push_back(static_cast<std::byte>(byte));

    if (uvalue == 0) {
      break;
    }
  }

  return result;
}

export constexpr auto write_varlong(varlong_t var) -> ByteArray {
  auto uvalue = std::bit_cast<varlong_t>(var);

  ByteArray result;
  result.reserve(10);

  while (true) {
    auto byte = static_cast<std::byte>(uvalue & 0x7F);

    uvalue >>= 7;

    if (uvalue != 0) {
      byte |= static_cast<std::byte>(0x80);
    }

    result.push_back(static_cast<std::byte>(byte));

    if (uvalue == 0) {
      break;
    }
  }

  return result;
}

export struct Packet {
  varint_t length;       //!< Packet length in both packet types.
  varint_t second_param; //!< Id in non-compressed and data length in compressed
  ByteArray data;        //!< Packet data
};

export struct ProfileProperty {
  String name;
  String value; //!< Base64 -> JSON
  std::optional<String> signature;
};

export using PacketResult =
    std::expected<std::pair<Packet, PacketPoolType>, ReadError>;

export struct Handshake {
public:
  static constexpr varint_t PacketID = 0x00;
  static constexpr varint_t Protocol = 777;
  HandshakeNextState state;
  std::uint16_t port;
  // NOLINTNEXTLINE(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers)
  String address;
};

export auto interpret_handshake(Packet packet)
    -> std::expected<Handshake, ReadError>;

export struct PingRequest {
  static constexpr varint_t PacketID = 0x01;
  std::int64_t timestamp;
};

export struct PongResponse {
  static constexpr varint_t PacketID = 0x01;
  std::int64_t timestamp;
};

export struct StatusResponse {
  static constexpr varint_t PacketID = 0x00;
  // NOLINTNEXTLINE(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers)
  String json_response;
};

export struct StatusRequest {
  static constexpr varint_t PackeID = 0x00;
};

export struct LoginStart {
  static constexpr varint_t PacketID = 0x00;
  String name;
  UUID PlayerUUID;
};

export struct EncryptionResponse {
  static constexpr varint_t PacketID = 0x01;
  ByteArray shared_secret;
  ByteArray verify_token;
};

export struct LoginPluginResponse {
  static constexpr varint_t PacketID = 0x02;
  bool successful;
  varint_t message_id;
  std::optional<ByteArray> data;
};

export struct LoginAcknowledgment {
  static constexpr varint_t PacketID = 0x03;
};

export struct LoginDisconnect {
  static constexpr varint_t PacketID = 0x00;
  String json_reason;
};

export struct EncryptionRequest {
  static constexpr varint_t PacketID = 0x01;
  ByteArray public_key;
  ByteArray verify_token;
  // NOLINTNEXTLINE(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers)
  String server_id;
};

export struct LoginSuccess {
  static constexpr varint_t PacketID = 0x02;
  PrefixedArray<ProfileProperty> properties;
  UUID player_uuid;
  String username;
};

export struct SetCompression {
  static constexpr varint_t PacketID = 0x03;
  varint_t threshold;
};

export struct LoginPluginRequest {
  static constexpr varint_t PacketID = 0x04;
  varint_t message_id;
  Identifier channel;
  ByteArray data;
};

using InterpretPacket =
    std::variant<Handshake, StatusResponse, PongResponse, SetCompression,
                 LoginStart, LoginDisconnect, LoginPluginRequest,
                 LoginPluginResponse, EncryptionRequest, EncryptionResponse,
                 LoginSuccess, LoginAcknowledgment>;

//! Интерпретирует пакет и вызывает соответствующую функцию-интерпретатор, обобщённая реализация
export auto interpret_packet(Packet, PacketPoolType)
    -> std::expected<InterpretPacket, ReadError>;
} // namespace Cuprum::Utils::Protocol
