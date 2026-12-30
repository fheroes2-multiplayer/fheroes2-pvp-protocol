#include "fheroes2_pvp_protocol/c_api.h"

#include <cstring>

#include "fheroes2_pvp_protocol/protocol.hpp"

using namespace fheroes2::pvp::protocol;

namespace {

bool IsKnownType(std::uint8_t type) {
    switch (static_cast<MsgType>(type)) {
    case MsgType::CreateRoom:
    case MsgType::RoomCreated:
    case MsgType::JoinRoom:
    case MsgType::GameStart:
    case MsgType::Error:
        return true;
    }
    return false;
}

} // namespace

uint16_t fheroes2_pvp_protocol_version(void) { return kProtocolVersion; }

uint32_t fheroes2_pvp_header_size(void) { return static_cast<uint32_t>(kHeaderSize); }

uint32_t fheroes2_pvp_max_payload_size(void) { return kMaxPayloadSize; }

int32_t fheroes2_pvp_encode_packet(uint8_t type, const uint8_t* payload, size_t payload_size, uint8_t* out,
                                   size_t out_size, size_t* written) {
    if (written == nullptr || (out == nullptr && out_size != 0) || (payload == nullptr && payload_size != 0)) {
        return FHEROES2_PVP_INVALID_ARGUMENT;
    }
    *written = 0;

    if (!IsKnownType(type)) {
        return FHEROES2_PVP_UNKNOWN_TYPE;
    }
    if (payload_size > kMaxPayloadSize) {
        return FHEROES2_PVP_PAYLOAD_TOO_LARGE;
    }
    if (out_size < kHeaderSize + payload_size) {
        return FHEROES2_PVP_BUFFER_TOO_SMALL;
    }

    const auto length = static_cast<std::uint32_t>(payload_size);
    out[0] = static_cast<std::uint8_t>((length >> 24) & 0xFF);
    out[1] = static_cast<std::uint8_t>((length >> 16) & 0xFF);
    out[2] = static_cast<std::uint8_t>((length >> 8) & 0xFF);
    out[3] = static_cast<std::uint8_t>(length & 0xFF);
    out[4] = type;

    if (payload_size != 0) {
        std::memcpy(out + kHeaderSize, payload, payload_size);
    }

    *written = kHeaderSize + payload_size;
    return FHEROES2_PVP_OK;
}

int32_t fheroes2_pvp_decode_header(const uint8_t* data, size_t size, uint32_t* payload_length, uint8_t* type) {
    if ((data == nullptr && size != 0) || payload_length == nullptr || type == nullptr) {
        return FHEROES2_PVP_INVALID_ARGUMENT;
    }
    if (size < kHeaderSize) {
        return FHEROES2_PVP_BUFFER_TOO_SMALL;
    }

    const std::uint32_t length = (static_cast<std::uint32_t>(data[0]) << 24)
                               | (static_cast<std::uint32_t>(data[1]) << 16)
                               | (static_cast<std::uint32_t>(data[2]) << 8)
                               | static_cast<std::uint32_t>(data[3]);

    if (length > kMaxPayloadSize) {
        return FHEROES2_PVP_PAYLOAD_TOO_LARGE;
    }
    if (!IsKnownType(data[4])) {
        return FHEROES2_PVP_UNKNOWN_TYPE;
    }

    *payload_length = length;
    *type = data[4];
    return FHEROES2_PVP_OK;
}
