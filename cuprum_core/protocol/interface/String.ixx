export module cuprum.protocol.string;

import std;

namespace Cuprum::Protocol::StringMans {
export constexpr std::size_t AddressLengthMax =
    static_cast<const std::size_t>(256 * 3);
export constexpr std::size_t JSONResponseLengthMax =
    static_cast<const std::size_t>(32767 * 3);
}  // namespace Cuprum::Protocol::StringMans
