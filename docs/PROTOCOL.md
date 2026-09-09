# ADCCS-Sim — Data Protocol Specification

Tài liệu này định nghĩa định dạng gói tin (packet format) trao đổi giữa **Sensor Simulator** (Python, bên phát) và **Core Processing Engine** (C++, bên nhận) qua UDP Socket. Đây là "hợp đồng" bắt buộc cả hai bên phải tuân thủ tuyệt đối — mọi thay đổi field phải cập nhật đồng thời cả Python lẫn C++ và bump version.

**Version:** 1.0
**Ngày cập nhật:** 30/08

---

## 1. Hệ tọa độ & quy ước góc (Convention)

- **Hệ quy chiếu:** Local tangent plane tại vị trí trạm quan sát (radar site), gốc tọa độ (0,0,0) là vị trí trạm.
- **Trục Cartesian nội bộ (sau khi convert, dùng trong Core Engine/Kalman Filter):**
  - `x` = hướng Đông (East)
  - `y` = hướng Bắc (North)
  - `z` = hướng lên trên (Up), độ cao so với mặt phẳng trạm quan sát
  - → Đây là quy ước **ENU (East-North-Up)**, chuẩn phổ biến trong hệ thống radar/GPS mặt đất.
- **Azimuth (phương vị):** đo từ hướng **Nam thật (True South)**, **tăng ngược chiều kim đồng hồ** (quy ước azimuth kiểu pháo phòng không — khác với compass bearing dân dụng thông thường, cần lưu ý khi so sánh tài liệu tham khảo khác). `azimuth = 0` → hướng Nam. `azimuth = π/2 rad (90°)` → hướng Đông. `azimuth = π rad (180°)` → hướng Bắc. `azimuth = 3π/2 rad (270°)` → hướng Tây.
- **Elevation (góc tà):** đo từ mặt phẳng ngang (horizontal plane) của trạm quan sát, dương là hướng lên trên. `elevation = 0` → cùng mặt phẳng ngang với trạm.
- **Đơn vị góc trong packet:** **radian** (không dùng độ/mil ở tầng dữ liệu — quy đổi sang mil chỉ thực hiện ở tầng hiển thị Qt UI nếu cần).

### Công thức chuyển đổi Polar → Cartesian (dùng trong `CoordinateConverter`)

```
x = range * cos(elevation) * sin(azimuth)     // East
y = -range * cos(elevation) * cos(azimuth)    // North (luu y dau am!)
z = range * sin(elevation)                     // Up
```

### Công thức nghịch đảo Cartesian → Polar (dùng trong Sensor Simulator)

```
range      = sqrt(x^2 + y^2 + z^2)
azimuth    = atan2(x, -y)   [0, 2*pi)
elevation  = asin(z / range)
range_rate = (x*vx + y*vy + z*vz) / range
```

### Ví dụ kiểm chứng (dùng làm test case)

| Input | Giá trị | Output mong đợi | Giải thích |
|---|---|---|---|
| range=1000, azimuth=0, elevation=0 | Nam, cùng mặt phẳng | x=0, y=-1000, z=0 | Mục tiêu ở chính hướng Nam, cách 1000m |
| range=1000, azimuth=π/2, elevation=0 | Đông, cùng mặt phẳng | x=1000, y=0, z=0 | Mục tiêu ở chính hướng Đông (90° ngược kim đồng hồ từ Nam) |
| range=1000, azimuth=π, elevation=0 | Bắc, cùng mặt phẳng | x=0, y=1000, z=0 | Mục tiêu ở chính hướng Bắc (180° từ Nam) |
| range=1000, azimuth=3π/2, elevation=0 | Tây, cùng mặt phẳng | x=-1000, y=0, z=0 | Mục tiêu ở chính hướng Tây |
| range=1000, azimuth=0, elevation=π/2 | Nam, thẳng đứng lên | x=0, y=0, z=1000 | Mục tiêu ở ngay trên trạm quan sát (elevation không phụ thuộc azimuth) |

*(Điền thêm test case của bạn vào bảng này khi làm bài tập tính tay.)*

---

## 2. Đơn vị đo lường (SI Units)

| Đại lượng | Đơn vị | Ghi chú |
|---|---|---|
| Khoảng cách / cự ly | mét (m) | |
| Góc (azimuth, elevation) | radian (rad) | |
| Vận tốc / range rate | mét/giây (m/s) | |
| Thời gian | mili-giây (ms), epoch Unix | Dùng `uint64_t` |
| Radar Cross-Section (RCS) | mét vuông (m²) | |

---

## 3. Định nghĩa Packet — `TargetPacket`

### 3.1 C++ (Core Engine, bên nhận)

```cpp
#pragma pack(push, 1)
struct TargetPacket {
    uint32_t track_id;      // ID định danh mục tiêu, duy nhất trong toàn hệ thống
    uint64_t timestamp_ms;  // Epoch, mili-giây — thời điểm đo

    float    range_m;       // Cự ly, mét
    float    azimuth_rad;   // Phương vị, radian (0 = Bắc, tăng theo chiều kim đồng hồ)
    float    elevation_rad; // Góc tà, radian (0 = mặt phẳng ngang)
    float    range_rate_ms; // Tốc độ biến thiên cự ly (Doppler), m/s. Dương = đang ra xa trạm

    float    rcs_m2;        // Radar Cross-Section, m^2 — dùng để phân loại mục tiêu (Factory Pattern)

    uint8_t  checksum;      // XOR toàn bộ byte của các field phía trên (không tính chính field checksum)
};
#pragma pack(pop)

static_assert(sizeof(TargetPacket) == 33, "TargetPacket size mismatch — kiểm tra lại packing!");
```

**Quyết định packing:** dùng `#pragma pack(push, 1)` để loại bỏ padding, đảm bảo layout byte-by-byte khớp chính xác với Python `struct.pack()`. Đã cân nhắc phương án manual serialization (an toàn/portable hơn) nhưng chọn packed struct để đơn giản hóa, phù hợp deadline — ghi chú rõ trade-off này để giải thích khi được hỏi.

Kích thước packet: `4 + 8 + 4*5 + 1 = 33 bytes`.

### 3.2 Python (Sensor Simulator, bên gửi)

Dùng module `struct`, định dạng tương ứng 1:1 với struct C++ ở trên. `<` = little-endian (khớp kiến trúc x86/x86_64 của máy dev).

```python
import struct

# Format string:
#   <  = little-endian
#   I  = uint32_t   (track_id)
#   Q  = uint64_t   (timestamp_ms)
#   f  = float      (range_m, azimuth_rad, elevation_rad, range_rate_ms, rcs_m2)
#   B  = uint8_t    (checksum)
PACKET_FORMAT = "<IQfffffB"
PACKET_SIZE = struct.calcsize(PACKET_FORMAT)  # phải bằng 33

def pack_target(track_id, timestamp_ms, range_m, azimuth_rad,
                 elevation_rad, range_rate_ms, rcs_m2):
    # Đóng gói tạm chưa có checksum để tính checksum trước
    payload = struct.pack("<IQfffff", track_id, timestamp_ms, range_m,
                           azimuth_rad, elevation_rad, range_rate_ms, rcs_m2)
    checksum = compute_checksum(payload)
    return payload + struct.pack("<B", checksum)

def compute_checksum(payload_bytes: bytes) -> int:
    cs = 0
    for b in payload_bytes:
        cs ^= b
    return cs
```

**Lưu ý quan trọng:** `struct.calcsize(PACKET_FORMAT)` trong Python **mặc định không có padding** khi dùng prefix `<` hoặc `>` (chuẩn hóa theo network byte order rules, không theo alignment của compiler C) — đây là lý do dùng `<` chứ không phải `@` (native alignment, có padding). Nếu quên dấu `<`, Python sẽ tự thêm padding và size sẽ lệch với C++.

### 3.3 Checksum — thuật toán (C++, bên nhận)

```cpp
uint8_t computeChecksum(const uint8_t* data, size_t len) {
    uint8_t cs = 0;
    for (size_t i = 0; i < len; ++i) {
        cs ^= data[i];
    }
    return cs;
}

bool validatePacket(const TargetPacket& pkt) {
    // Tính checksum trên toàn bộ struct trừ field checksum cuối cùng
    size_t payloadSize = sizeof(TargetPacket) - sizeof(pkt.checksum);
    uint8_t expected = computeChecksum(reinterpret_cast<const uint8_t*>(&pkt), payloadSize);
    return expected == pkt.checksum;
}
```

---

## 4. Quy tắc vận hành

- **Tần số gửi:** cấu hình được, mặc định 10–50 Hz (đọc từ `config.json`, không hardcode).
- **Xử lý packet lỗi checksum:** Core Engine loại bỏ (drop) packet, tăng bộ đếm `dropped_packet_count`, ghi log mức WARN, **không** crash hệ thống.
- **Xử lý mất gói (packet loss mô phỏng):** Sensor Simulator có thể chủ động bỏ qua không gửi 1 số packet theo xác suất cấu hình được, để test khả năng chịu lỗi của Core Engine (track không bị "giật" khi thiếu 1-2 mẫu).
- **Track timeout:** nếu Core Engine không nhận packet nào cho 1 `track_id` trong khoảng thời gian cấu hình được (mặc định 2 giây), đánh dấu track là `LOST` và phát event tương ứng qua Event Bus.

---

## 5. Việc chuyển đổi tọa độ diễn ra ở đâu (kiến trúc)

`TargetPacket` (polar) → **Parser Stage** → `CoordinateConverter::polarToCartesian()` → `Track` object (lưu Cartesian nội bộ) → Ring Buffer / Kalman Filter.

Lý do giữ Cartesian nội bộ (không giữ polar xuyên suốt hệ thống): công thức chuyển động thẳng đều (constant velocity model) trong Kalman Filter đơn giản và ổn định hơn nhiều khi biểu diễn bằng Cartesian so với polar (đạo hàm của polar theo thời gian phức tạp hơn do có thành phần góc).

---

