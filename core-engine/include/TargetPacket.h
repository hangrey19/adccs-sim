#pragma once
#include <cstdint>
#include <cstddef>  // size_t

// PHAI khop chinh xac voi docs/PROTOCOL.md va sensor-sim/simulator.py
// Bat ky thay doi field nao o day BAT BUOC phai dong bo lai ca 2 file kia.

#pragma pack(push, 1)
struct TargetPacket {
    uint32_t track_id;      // ID dinh danh muc tieu
    uint64_t timestamp_ms;  // Epoch, mili-giay

    float    range_m;       // Cu ly, met
    float    azimuth_rad;   // Phuong vi, radian (0 = Bac, tang theo chieu kim dong ho)
    float    elevation_rad; // Goc ta, radian
    float    range_rate_ms; // Toc do bien thien cu ly (Doppler), m/s

    float    rcs_m2;        // Radar Cross-Section, m^2

    uint8_t  checksum;      // XOR toan bo byte cac field phia tren
};
#pragma pack(pop)

static_assert(sizeof(TargetPacket) == 33,
              "TargetPacket size mismatch — kiem tra lai packing! "
              "Neu thay doi struct, phai cap nhat lai so 33 nay VA docs/PROTOCOL.md VA simulator.py");

// Tinh checksum tren 1 vung byte - dung chung ca luc validate goi tin nhan duoc
inline uint8_t computeChecksum(const uint8_t* data, size_t len) {
    uint8_t cs = 0;
    for (size_t i = 0; i < len; ++i) {
        cs ^= data[i];
    }
    return cs;
}

// Kiem tra checksum cua 1 TargetPacket da nhan duoc
inline bool validatePacket(const TargetPacket& pkt) {
    size_t payloadSize = sizeof(TargetPacket) - sizeof(pkt.checksum);
    uint8_t expected = computeChecksum(reinterpret_cast<const uint8_t*>(&pkt), payloadSize);
    return expected == pkt.checksum;
}
