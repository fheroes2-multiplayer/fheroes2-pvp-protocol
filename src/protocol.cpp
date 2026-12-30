#include "fheroes2_pvp_protocol/protocol.hpp"

#include "fheroes2_pvp_protocol/c_api.h"

namespace fheroes2::pvp::protocol {

std::optional<std::vector<std::uint8_t>> EncodePacket(MsgType type, const std::vector<std::uint8_t>& payload) {
    if (payload.size() > kMaxPayloadSize) {
        return std::nullopt;
    }

    std::vector<std::uint8_t> buffer(kHeaderSize + payload.size());
    std::size_t written = 0;
    if (fheroes2_pvp_encode_packet(static_cast<std::uint8_t>(type), payload.data(), payload.size(), buffer.data(),
                                   buffer.size(), &written)
        != FHEROES2_PVP_OK) {
        return std::nullopt;
    }
    return buffer;
}

std::optional<PacketHeader> DecodeHeader(const std::uint8_t* data, std::size_t size) {
    std::uint32_t length = 0;
    std::uint8_t type = 0;
    if (fheroes2_pvp_decode_header(data, size, &length, &type) != FHEROES2_PVP_OK) {
        return std::nullopt;
    }
    return PacketHeader{length, static_cast<MsgType>(type)};
}

} // namespace fheroes2::pvp::protocol
