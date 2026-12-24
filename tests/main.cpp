#include "fheroes2_pvp_protocol/protocol.hpp"

#include <iostream>

int main() {
    using namespace fheroes2::pvp::protocol;

    const std::vector<std::uint8_t> roomCode = {'A', '9', 'F', '2'};
    const auto frame = EncodePacket(MsgType::JoinRoom, roomCode);

    if (frame.size() != kHeaderSize + 4) {
        std::cerr << "Invalid encoded frame size\n";
        return 1;
    }

    const auto header = DecodeHeader(frame.data(), frame.size());
    if (!header.has_value() || header->payloadLength != 4 || header->type != MsgType::JoinRoom) {
        std::cerr << "Failed to decode valid header\n";
        return 1;
    }

    const auto shortHeader = DecodeHeader(frame.data(), 3);
    if (shortHeader.has_value()) {
        std::cerr << "Expected nullopt for short buffer\n";
        return 1;
    }

    std::cout << "fheroes2_pvp_protocol v" << kProtocolVersion << " build & test OK\n";
    return 0;
}
