#include "fheroes2_pvp_protocol/protocol.hpp"

#include <cstring>

namespace fheroes2::pvp::protocol {

std::vector<std::uint8_t> EncodePacket(MsgType type, const std::vector<std::uint8_t>& payload) {
    const auto length = static_cast<std::uint32_t>(payload.size());
    std::vector<std::uint8_t> buffer(kHeaderSize + length);

    // BigEndian длина (4 байта)
    buffer[0] = static_cast<std::uint8_t>((length >> 24) & 0xFF);
    buffer[1] = static_cast<std::uint8_t>((length >> 16) & 0xFF);
    buffer[2] = static_cast<std::uint8_t>((length >> 8) & 0xFF);
    buffer[3] = static_cast<std::uint8_t>(length & 0xFF);

    // Тип пакета (1 байт)
    buffer[4] = static_cast<std::uint8_t>(type);

    // Тело пакета
    if (!payload.empty()) {
        std::memcpy(buffer.data() + kHeaderSize, payload.data(), payload.size());
    }

    return buffer;
}

std::optional<PacketHeader> DecodeHeader(const std::uint8_t* data, std::size_t size) {
    if (data == nullptr || size < kHeaderSize) {
        return std::nullopt;
    }

    const std::uint32_t length = (static_cast<std::uint32_t>(data[0]) << 24)
                               | (static_cast<std::uint32_t>(data[1]) << 16)
                               | (static_cast<std::uint32_t>(data[2]) << 8)
                               | static_cast<std::uint32_t>(data[3]);

    if (length > kMaxPayloadSize) {
        return std::nullopt;
    }

    return PacketHeader{
        length,
        static_cast<MsgType>(data[4])
    };
}

} // namespace fheroes2::pvp::protocol
