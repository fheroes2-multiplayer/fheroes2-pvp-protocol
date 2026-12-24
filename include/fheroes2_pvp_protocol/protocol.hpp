#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace fheroes2::pvp::protocol {

constexpr uint16_t kProtocolVersion = 1;
constexpr std::size_t kHeaderSize = 5; // 4 байта длина (BigEndian) + 1 байт тип пакета
constexpr std::uint32_t kMaxPayloadSize = 10 * 1024 * 1024; // Лимит 10 МБ на пакет

enum class MsgType : std::uint8_t {
    CreateRoom  = 0x01,
    RoomCreated = 0x02,
    JoinRoom    = 0x03,
    GameStart   = 0x04,
    TurnData    = 0x05,
    Error       = 0xFF
};

struct PacketHeader {
    std::uint32_t payloadLength{0};
    MsgType type{MsgType::Error};
};

// Собирает готовый бинарный фрейм [4B length][1B type][payload] для отправки в сокет
std::vector<std::uint8_t> EncodePacket(MsgType type, const std::vector<std::uint8_t>& payload = {});

// Безопасно разбирает 5-байтовый заголовок из буфера (проверяет nullptr, размер >= 5 и лимит длины)
std::optional<PacketHeader> DecodeHeader(const std::uint8_t* data, std::size_t size);

} // namespace fheroes2::pvp::protocol
