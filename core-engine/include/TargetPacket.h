#pragma once

#include <cstdint>
#include <cstddef>      // size_t

// Bat ki thay doi nao tai file nay can phai dong bo lai voi docs/PROTOCOL.md va sensor-sim/simulator.py

#pragma pack(push, 1)
struct TargetPacket
{
    uint32_t track_id;      // ID dinh danh muc tieu
    uint64_t timestamp_ms;  // Epoch, milis

    float range_m;          // Cu ly, m
    float azimuth_rad;      // Phuong vi, rad (0 = Bac, tang theo chieu kim dong ho)
    float elevation_rad;    // Goc ta, rad
    float range_rate_ms;    // Toc do bien thien cu ly (Doppler), ms

    float rcs_m2;           // Radar Cross-Section,, m^2

    uint8_t check_sum;      // XOR toan bo byte cac field phia tren
};
#pragma pack(pop)

static_assert(sizeof(TargetPacket) == 33,
                "TargetPacket size mismatch - kiem tra lai packing! "
                "Neu thay doi struct, phai cap nhat lai tham so 33 nay va docs/PROTOCOL.md, sensor-sim/simulator.py");

// Tinh checksum tren 1 vung byte - dung chung cho validate va goi tin nhan duoc
inline uint8_t computeChecksum(const uint8_t* data, size_t len) {
    uint8_t cs = 0;
    for (size_t i = 0; i < len; i++) {
        cs ^= data[i];
    }
    return cs;
}

// Kiem tra checksum cua 1 TargetPacket nhan duoc
inline bool validatePacket(const TargetPacket& pkt) {
    size_t payloadSize = sizeof(TargetPacket) - sizeof(pkt.check_sum);
    uint8_t expected = computeChecksum(reinterpret_cast<const uint8_t*>(&pkt), payloadSize);

    return expected == pkt.check_sum;
}