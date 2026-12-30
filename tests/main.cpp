#include "fheroes2_pvp_protocol/protocol.hpp"

#include <iostream>
#include <type_traits>

using namespace fheroes2::pvp::protocol;

// Фиксируют формат передачи, чтобы он не изменился случайно.
static_assert(kProtocolVersion == 1);
static_assert(kHeaderSize == 5);
static_assert(kMaxPayloadSize == 4096);
static_assert(std::is_same_v<std::underlying_type_t<MsgType>, std::uint8_t>);
static_assert(static_cast<std::uint8_t>(MsgType::CreateRoom) == 0x01);
static_assert(static_cast<std::uint8_t>(MsgType::RoomCreated) == 0x02);
static_assert(static_cast<std::uint8_t>(MsgType::JoinRoom) == 0x03);
static_assert(static_cast<std::uint8_t>(MsgType::GameStart) == 0x04);
static_assert(static_cast<std::uint8_t>(MsgType::Error) == 0xFF);

namespace {

bool Check(bool condition, const char* message) {
    if (!condition) {
        std::cerr << message << '\n';
    }
    return condition;
}

bool TestCodec() {
    const std::vector<std::uint8_t> expected = {0, 0, 0, 4, 0x03, 'A', '9', 'F', '2'};
    const auto frame = EncodePacket(MsgType::JoinRoom, {'A', '9', 'F', '2'});
    const auto maxFrame = EncodePacket(MsgType::JoinRoom, std::vector<std::uint8_t>(kMaxPayloadSize));
    const auto emptyFrame = EncodePacket(MsgType::GameStart);
    if (!Check(frame == expected, "Unexpected frame bytes") || !Check(maxFrame.has_value(), "Max payload rejected")
        || !Check(emptyFrame && emptyFrame->size() == kHeaderSize, "Empty payload rejected")) {
        return false;
    }

    const auto header = DecodeHeader(frame->data(), frame->size());
    const auto maxHeader = DecodeHeader(maxFrame->data(), maxFrame->size());
    const std::uint8_t tooLong[] = {0, 0, 0x10, 0x01, 0x03};
    const std::uint8_t unknownType[] = {0, 0, 0, 0, 0x05};

    return Check(header && header->payloadLength == 4 && header->type == MsgType::JoinRoom, "Valid header rejected")
           && Check(maxHeader && maxHeader->payloadLength == kMaxPayloadSize, "Max header rejected")
           && Check(!EncodePacket(MsgType::JoinRoom, std::vector<std::uint8_t>(kMaxPayloadSize + 1)),
                    "Oversized payload encoded")
           && Check(!EncodePacket(static_cast<MsgType>(0x05)), "Unknown type encoded")
           && Check(!DecodeHeader(nullptr, kHeaderSize), "Null buffer decoded")
           && Check(!DecodeHeader(frame->data(), kHeaderSize - 1), "Short buffer decoded")
           && Check(!DecodeHeader(tooLong, sizeof(tooLong)), "Oversized length decoded")
           && Check(!DecodeHeader(unknownType, sizeof(unknownType)), "Unknown type decoded");
}

} // namespace

int main() {
    const PacketHeader header;
    const Packet packet;

    if (header.payloadLength != 0 || header.type != MsgType::Error) {
        std::cerr << "Unexpected PacketHeader defaults\n";
        return 1;
    }
    if (packet.type != MsgType::Error || !packet.payload.empty()) {
        std::cerr << "Unexpected Packet defaults\n";
        return 1;
    }

    if (!TestCodec()) {
        return 1;
    }

    std::cout << "fheroes2_pvp_protocol v" << kProtocolVersion << " OK\n";
    return 0;
}
