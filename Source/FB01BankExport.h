#pragma once
#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace fb01Export {
// Matches the audition-tested experimental bank: bank index 4, low nibble first.
// This is a file envelope only; no MIDI is sent by this exporter.
inline std::vector<uint8_t> encode(const std::array<uint8_t, 3072>& voices,
                                   const std::string& name) {
    std::vector<uint8_t> out{0xf0, 0x43, 0x75, 0x00, 0x00, 0x00, 0x04};
    out.reserve(6363);
    std::array<uint8_t, 32> header{};
    for (size_t i = 0; i < 8; ++i) {
        const auto c = i < name.size() ? static_cast<unsigned char>(name[i]) : 32;
        header[i] = static_cast<uint8_t>(c >= 32 && c <= 126 ? c : 32);
    }
    auto block = [&out](const uint8_t* bytes, int size) {
        out.push_back(static_cast<uint8_t>((size * 2) >> 7));
        out.push_back(static_cast<uint8_t>((size * 2) & 127));
        int sum = 0;
        for (int i = 0; i < size; ++i) {
            const int lo = bytes[i] & 15, hi = bytes[i] >> 4;
            out.push_back(static_cast<uint8_t>(lo));
            out.push_back(static_cast<uint8_t>(hi));
            sum += lo + hi;
        }
        out.push_back(static_cast<uint8_t>((128 - (sum & 127)) & 127));
    };
    block(header.data(), 32);
    for (int i = 0; i < 48; ++i) block(voices.data() + i * 64, 64);
    out.push_back(0xf7);
    return out;
}
}
