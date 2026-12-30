#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace fheroes2::pvp::protocol {

constexpr uint16_t kProtocolVersion = 1;
constexpr std::size_t kHeaderSize = 5;
constexpr std::uint32_t kMaxPayloadSize = 4 * 1024;

enum class MsgType : std::uint8_t {
    CreateRoom  = 0x01,
    RoomCreated = 0x02,
    JoinRoom    = 0x03,
    GameStart   = 0x04,
    Error       = 0xFF
};

struct PacketHeader {
    std::uint32_t payloadLength{0};
    MsgType type{MsgType::Error};
};

struct Packet {
    MsgType type{MsgType::Error};
    std::vector<std::uint8_t> payload;
}

} // namespace fheroes2::pvp::protocol
