#ifndef PACKET_H
#define PACKET_H

#include <cstdint>
#include <vector>
#include <cstddef>

using Bytes = std::vector<std::uint8_t>;

struct Packet {
    std::uint8_t id;
    Bytes data;

    Bytes serialize() const {
        Bytes out;
        out.push_back(id);
        out.push_back(static_cast<std::uint8_t>(data.size()));
        for (std::size_t i = 0; i < data.size(); ++i) {
            out.push_back(data[i]);
        }
        if (data.size() % 2 == 1) {
            out.push_back(0x00);
        }
        return out;
    }
};

#endif // PACKET_H
