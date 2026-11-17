export module cuprum.utils.string;

import std;

namespace Cuprum::Utils::String {
namespace Protocol {
export constexpr std::size_t AddressLengthMax = static_cast<const std::size_t>(256 * 3);
export constexpr std::size_t JSONResponseLengthMax =
    static_cast<const std::size_t>(32767 * 3);
}; // namespace Protocol
} // namespace Cuprum::Utils::String
