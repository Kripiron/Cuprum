module;
#include <expected>
#include <utility>
module cuprum.protocol;

import cuprum.protocol.string;
import cuprum.utils.types;
import cuprum.logging;

namespace Cuprum::Protocol {
//! Тупо функция-обёртка над логгированием для уменьшения функции вывода
constexpr auto var_int_failed(VarIntError err) -> void {
  Logging::fatal("VarIntError, {}", Utils::Types::enum_to_string(err));
}

constexpr auto string_failed(StringError err) -> void {
  Logging::fatal("StringError: {}", Utils::Types::enum_to_string(err));
}

//! Интерпретирует пакет и вызывает соответствующую функцию-интерпретатор,
//! обобщённая реализация
auto interpret_packet(Packet packet, PacketPoolType pool_type)
    -> std::expected<InterpretPacket, ReadError> {
  switch (pool_type) {
    case PacketPoolType::Handshaking:
      return interpret_handshake(packet);
    default:
      return std::unexpected(ReadError::UnsupportedPacket);
  }
};

//! Интерпретация handshake пакета
auto interpret_handshake(Packet packet) -> std::expected<Handshake, ReadError> {
  auto len = packet.length;
  auto data_view = std::span<std::byte>(packet.data);

  if (packet.second_param != 0x00) {
    return std::unexpected(ReadError::UnknownPacketId);
  }

  auto pv_wrapped = read_varint(data_view);

  if (!pv_wrapped) {
    std::println("VarIntError: {}",
                 Utils::Types::enum_to_string(pv_wrapped.error()));
    return std::unexpected(ReadError::MalformedVarInt);
  }

  auto [protocol_version, lastbyte] = pv_wrapped.value();
  if (protocol_version != Handshake::PacketID) {
    return std::unexpected(ReadError::UnsupportedProtocolVersion);
  }

  auto str_len_wrapped =
      read_varint(data_view.subspan(static_cast<std::size_t>(++lastbyte)));

  if (!str_len_wrapped) {
    var_int_failed(str_len_wrapped.error());
    return std::unexpected(ReadError::MalformedVarInt);
  }

  auto [str_length, used] = str_len_wrapped.value();
  lastbyte += used;
  if (std::cmp_greater(str_length, StringMans::AddressLengthMax)) {
    return std::unexpected(ReadError::InvalidPacketData);
  }

  auto address_wrapped =
      read_string(data_view.subspan(static_cast<std::size_t>(++lastbyte)));
  if (!address_wrapped) {
    string_failed(address_wrapped.error());
    return std::unexpected(ReadError::MalformedString);
  }
  String addr;
  std::tie(addr, used) = address_wrapped.value();
  lastbyte += used;

  auto port = std::bit_cast<std::uint16_t>([&] -> std::uint16_t {
    auto data = data_view.subspan(++lastbyte);
    std::uint16_t ret = 0;
    ret |= (std::to_integer<std::uint8_t>(data[0]) & 0x7F);       // NOLINT
    ret |= (std::to_integer<std::uint8_t>(data[1]) & 0x7F) << 7;  // NOLINT
    return ret;
  }());

  auto state_wrapped =
      read_varint(data_view.subspan(static_cast<std::size_t>(++lastbyte)));

  if (!state_wrapped) {
    var_int_failed(state_wrapped.error());
    return std::unexpected(ReadError::MalformedVarInt);
  }
  varint_t state = 0;
  std::tie(state, used) = state_wrapped.value();
  if (state < 1 || state > 3) {
    std::println("Malformed Enum(intent): TooBig");
    return std::unexpected(ReadError::MalformedEnum);
  }

  return Handshake{
      .state = static_cast<HandshakeNextState>(state),
      .port = port,
      .address = addr,
  };
}
}  // namespace Cuprum::Protocol
