# ADCCS-Sim
### Air Defense Command & Control System Simulator

Hệ thống mô phỏng giám sát & theo dõi mục tiêu thời gian thực, gồm 4 thành phần: Sensor Simulator (Python) phát dữ liệu radar giả lập qua UDP, Core Processing Engine (C++11, multithreaded) xử lý/dự đoán quỹ đạo bằng Kalman Filter, Qt5 GUI hiển thị màn hình radar (PPI Display) + bảng điều khiển thời gian thực, và Analysis Tool (Python) so sánh định lượng Kalman Filter với Linear Extrapolation baseline.

> **Lưu ý phạm vi dự án:** Đây là dự án cá nhân mô phỏng thuần túy về xử lý dữ liệu, thuật toán bám bắt mục tiêu và giao diện giám sát — tương tự các hệ thống quản lý không lưu/hàng hải dân dụng. Dự án **không** chứa và không mô phỏng bất kỳ logic điều khiển hỏa lực, dẫn đường hay hệ thống vũ khí nào. Mục đích duy nhất là minh họa kỹ năng lập trình hệ thống (C++, multithreading, network programming, Qt).

---

## Trạng thái dự án

✅ **Hoàn thành** — Core Engine + Qt5 GUI + Analysis Tool đã build và test thật.
Xem chi tiết đầy đủ (kiến trúc, bug đã phát hiện & sửa, kết quả đo lường,
chuẩn bị phỏng vấn) tại **[`docs/FINAL_SUMMARY.md`](docs/FINAL_SUMMARY.md) — đọc file này trước tiên.**

| Thành phần | Trạng thái | Kiểm chứng |
|---|---|---|
| Data Protocol Spec | ✅ | [`docs/PROTOCOL.md`](docs/PROTOCOL.md) |
| Sensor Simulator (Python) | ✅ | Chạy thật, gửi UDP đúng định dạng, có nhiễu đo giả lập |
| Core Engine — Network & Threading | ✅ | ThreadSanitizer: 0 race condition |
| Core Engine — Kalman Filter & Threat Scoring | ✅ | 22/22 unit test pass |
| Qt5 GUI | ✅ | Build + chạy thật, verify bằng screenshot |
| Python Analysis Script | ✅ | RMSE Kalman ~26.6m vs Linear ~74.7m (giảm ~64%) |

---

## Kiến trúc

```
sensor-sim/simulator.py (Python)
        │  UDP, toa do cuc (range, azimuth, elevation, range_rate)
        │  azimuth=0 tai Nam, tang NGUOC chieu kim dong ho
        ▼
core-engine (C++11)
  NetworkReceiver ──(ThreadSafeQueue)──► main loop
                                            │
                                            ├─ validatePacket() (checksum)
                                            ├─ CoordinateConverter (polar→Cartesian)
                                            ├─ TrackManager.updateTrack()
                                            │     ├─ Track (KalmanFilter3D rieng moi track)
                                            │     ├─ ThreatScorer
                                            │     └─ TargetFactory
                                            └─ EventBus (Observer) ──► IEventListener
                                                    │
                        ┌───────────────────────────┤
              ConsoleEventListener            QtEventListener
              (adccs_core)                    (adccs_gui, qua Qt signal/slot
                                                an toan cross-thread)

analysis-tool/analyze.py (Python)
  Doc tracking_log.csv → tinh RMSE Kalman vs Linear Extrapolation → xuat bieu do
```

Chi tiết định dạng packet, hệ tọa độ, đơn vị đo: xem [`docs/PROTOCOL.md`](docs/PROTOCOL.md).
Chi tiết kiến trúc, bug đã sửa, kết quả đo: xem [`docs/FINAL_SUMMARY.md`](docs/FINAL_SUMMARY.md).

---

## Công nghệ sử dụng

- **C++11** — Core Processing Engine, build bằng CMake
- **Qt5** (Widgets) — GUI giám sát điều khiển (PPI Display vẽ bằng QPainter, Control Panel qua QAbstractTableModel)
- **Python 3** — Sensor Simulator, script phân tích dữ liệu (Matplotlib)
- **Custom lightweight test harness** (`<cassert>`-based) — unit test cho Core Engine
- **ThreadSanitizer** — kiểm tra race condition
- Design Patterns: Observer (Event Bus), Factory (Target profile), Singleton (Config Manager, Logger), Dependency Injection (TrackManager), MVC (Qt GUI)
- `SimpleJsonParser` tự viết tay (không phụ thuộc thư viện ngoài — xem lý do trong `docs/FINAL_SUMMARY.md`)

---

## Cấu trúc thư mục

```
adccs-sim/
├── .gitignore
├── README.md
├── docs/
│   ├── FINAL_SUMMARY.md    # ĐỌC FILE NÀY TRƯỚC — kiến trúc, bug đã sửa, Q&A phỏng vấn
│   ├── PROTOCOL.md          # Định dạng packet, quy ước tọa độ
│   └── PLAN.md               # Kế hoạch triển khai 22 ngày gốc
├── sensor-sim/
│   ├── simulator.py           # Có --range-noise-std, --angle-noise-std-deg
│   ├── scenario.json
│   └── debug_listener.py
├── core-engine/
│   ├── CMakeLists.txt
│   ├── config.json
│   ├── include/                # 15 header (Track, TrackManager, KalmanFilter, EventBus...)
│   ├── src/                     # 7 source
│   └── tests/                   # 5 test suite, 22 test case
├── gui/
│   ├── CMakeLists.txt
│   ├── include/                # MainWindow, PpiWidget, TrackTableModel, QtEventListener
│   └── src/
└── analysis-tool/
    └── analyze.py
```

---

## Hướng dẫn build & chạy

### Cài môi trường
```bash
sudo apt update
sudo apt install build-essential cmake qtbase5-dev python3 python3-pip
pip3 install matplotlib --break-system-packages
```

### Build Core Engine
```bash
cd core-engine
mkdir -p build && cd build
cmake ..
make -j$(nproc)
```

### Chạy toàn bộ unit test
```bash
cd core-engine/build
for t in test_coordinate_converter test_simple_json_parser test_ring_buffer \
         test_kalman_filter test_threat_scorer; do
    echo "=== $t ===" && ./$t
done
```

### Build Qt5 GUI
```bash
cd gui
mkdir -p build && cd build
cmake ..
make -j$(nproc)
```

### Chạy demo đầy đủ (console)
```bash
# Terminal 1
cd core-engine/build && ./adccs_core

# Terminal 2 — --range-noise-std/--angle-noise-std-deg mo phong nhieu do radar
# that, can thiet de thay ro loi ich cua Kalman Filter (xem docs/FINAL_SUMMARY.md muc 8)
cd sensor-sim && python3 simulator.py --scenario scenario.json --rate 20 \
    --range-noise-std 8 --angle-noise-std-deg 0.3
```

### Chạy demo đầy đủ (GUI)
```bash
# Terminal 1
cd gui/build && cp ../../core-engine/config.json . && ./adccs_gui

# Terminal 2 (giống console, xem lệnh ở trên)
```

### Phân tích RMSE Kalman vs Linear
```bash
cd analysis-tool
python3 analyze.py ../core-engine/build/tracking_log.csv
```

**Hướng dẫn build/test đầy đủ hơn (kèm ThreadSanitizer, xử lý lỗi thường gặp):**
xem [`docs/FINAL_SUMMARY.md`](docs/FINAL_SUMMARY.md) mục 4.

---

## Kế hoạch phát triển gốc

Xem lộ trình chi tiết theo ngày tại [`docs/PLAN.md`](docs/PLAN.md) (tài liệu tham khảo lịch sử — trạng thái thực tế cuối cùng xem tại `docs/FINAL_SUMMARY.md`).

---

## Ghi chú

Dự án được xây dựng như một bài tập cá nhân nhằm thực hành lập trình hệ thống trên Linux (C++ multithreading, network programming) và phát triển GUI thời gian thực với Qt5. Toàn bộ code trong repo đã được build và test thật (không chỉ viết theo lý thuyết) — chi tiết quá trình debug thực tế, bao gồm các bug đã gặp và cách sửa, được ghi lại đầy đủ trong `docs/FINAL_SUMMARY.md` để phục vụ chuẩn bị phỏng vấn.
