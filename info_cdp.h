#ifndef INFO_CDP_H
#define INFO_CDP_H
#include "packet.h"
#include <vector>

struct CCGroup { std::string code; std::uint32_t location; std::uint32_t size;};

inline void writeBE32(Bytes& out, std::size_t offset, std::uint32_t value) {
    out[offset] = static_cast<std::uint8_t>(value >> 24);
    out[offset + 1] = static_cast<std::uint8_t>((value >> 16) & 0xFF);
    out[offset + 2] = static_cast<std::uint8_t>((value >> 8) & 0xFFFF);
    out[offset + 3] = static_cast<std::uint8_t>(value & 0xFFFFFF);
}

inline void writeBE16(Bytes& out, std::size_t offset, std::uint16_t value) {
    out[offset] = static_cast<std::uint8_t>(value >> 8);
    out[offset + 1] = static_cast<std::uint8_t>(value & 0xFF);
}

inline void cc_Group(
    Bytes& out,
    std::size_t offset,
    const char* code,
    const std::uint32_t loc,
    const std::uint32_t siz
    ) {
    out[offset] = code[0];
    out[offset + 1] = code[1];
    writeBE32(out, offset + 2, loc);
    writeBE32(out, offset + 6, siz);
}

inline Bytes makeInfoCdp(
    const char* version = "0100",
    const char* albumID = "",
    const std::uint16_t numVol = 1,
    const std::uint16_t numSet = 1,
    const std::uint8_t numCountry = 1,
    const char* countryCode = "JP",
    const std::uint32_t subInfoLoc = 1,
    const std::uint32_t subInfoSiz = 1
    ) {
    Bytes cdp(2048, 0x00);
    const char* sysIdentifier = "CD_PLUS ";
    for (std::size_t i = 0; i < 8; ++i) {
        cdp[i] = sysIdentifier[i];
    }
    for (std::size_t i = 0; i < 4; ++i) {
        cdp[8 + i] = version[i];
    }
    for (std::size_t i = 0; i < 16; ++i) {
        cdp[12 + i] = 0x20;
    }
    for (std::size_t i = 0; i < 16 && albumID[i] != '\0'; ++i) {
        cdp[12 + i] = albumID[i];
    }
    writeBE16(cdp, 28, numVol);
    writeBE16(cdp, 30, numSet);
    cdp[32] = numCountry;
    for (std::size_t i = 0; i < numCountry; ++i) {
        const std::size_t groupNum = (i * 10) + 48;
        cc_Group(cdp, groupNum, countryCode, subInfoLoc, subInfoSiz);
    }
    return cdp;
}

#endif // INFO_CDP_H
