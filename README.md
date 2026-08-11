# ADCCS-Sim
### Air Defense Command & Control System Simulator

Hệ thống mô phỏng giám sát & theo dõi mục tiêu thời gian thực, gồm 3 thành phần: Sensor Simulator (Python) phát dữ liệu radar giả lập qua UDP, Core Processing Engine (C++17, multithreaded) xử lý/dự đoán quỹ đạo bằng Kalman Filter, và Qt6 GUI hiển thị màn hình radar (PPI Display) + bảng điều khiển thời gian thực.

> **Lưu ý phạm vi dự án:** Đây là dự án cá nhân mô phỏng thuần túy về xử lý dữ liệu, thuật toán bám bắt mục tiêu và giao diện giám sát — tương tự các hệ thống quản lý không lưu/hàng hải dân dụng. Dự án **không** chứa và không mô phỏng bất kỳ logic điều khiển hỏa lực, dẫn đường hay hệ thống vũ khí nào. Mục đích duy nhất là minh họa kỹ năng lập trình hệ thống (C++, multithreading, network programming, Qt).

---

## Trạng thái dự án

🚧 **Đang phát triển** — Xem tiến độ chi tiết tại [`docs/PLAN.md`](docs/PLAN.md).

| Thành phần | Trạng thái |
|---|---|
| Data Protocol Spec | ✅ Hoàn thành ([`docs/PROTOCOL.md`](docs/PROTOCOL.md)) |
| Sensor Simulator (Python) | 🔲 Chưa bắt đầu |
| Core Engine — Network & Threading | 🔲 Chưa bắt đầu |
| Core Engine — Kalman Filter & Threat Scoring | 🔲 Chưa bắt đầu |
| Qt6 GUI | 🔲 Chưa bắt đầu |
| Python Analysis Script | 🔲 Chưa bắt đầu |

---

## Kiến trúc

![Kiến trúc](./images/SA.png)

Chi tiết định dạng packet, hệ tọa độ, đơn vị đo: xem [`docs/PROTOCOL.md`](docs/PROTOCOL.md).

---

## Công nghệ sử dụng

- **C++17/20** — Core Processing Engine, build bằng CMake
- **Qt6** (Widgets) — GUI giám sát điều khiển
- **Python 3** — Sensor Simulator, script phân tích dữ liệu (Pandas/Matplotlib)
- **Google Test / Catch2** — unit test cho Core Engine
- **Valgrind** — kiểm tra memory leak
- Design Patterns: Observer (Event Bus), Factory (Target profile), Singleton (Config Manager), MVC (Qt GUI)

---

## Cấu trúc thư mục

![Cấu trúc thư mục](./images/file.png)

---

## Hướng dẫn build & chạy

> *(Sẽ cập nhật khi từng thành phần hoàn thành — hiện tại repo đang ở giai đoạn thiết kế protocol.)*

### Yêu cầu môi trường
- Ubuntu 22.04+ (hoặc distro Linux tương đương)
- GCC/Clang hỗ trợ C++17, CMake ≥ 3.16
- Qt6 (`qt6-base-dev`)
- Python 3.10+, `pip install -r sensor-sim/requirements.txt`

### Build Core Engine
```bash
cd core-engine
mkdir build && cd build
cmake ..
make -j$(nproc)
```

### Chạy Sensor Simulator
```bash
cd sensor-sim
python3 simulator.py --scenario scenario.json
```

### Chạy Core Engine
```bash
./core-engine/build/adccs_core --config config.json
```

### Chạy GUI
```bash
./gui/build/adccs_gui
```

---

## Kế hoạch phát triển

Xem lộ trình chi tiết theo ngày tại [`docs/PLAN.md`](docs/PLAN.md).

---

## Ghi chú

Dự án được xây dựng như một bài tập cá nhân nhằm thực hành lập trình hệ thống trên Linux (C++ multithreading, network programming) và phát triển GUI thời gian thực với Qt6.