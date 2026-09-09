# ADCCS-Sim
**Deadline: 01/09 | Hôm nay: 10/08 | Tổng: 22 ngày**

---

## Phân bổ thời gian mới

| Khối | Số ngày | Trước đây | Bây giờ |
|---|---|---|---|
| Sensor Simulator (Python) | 2 ngày | 4 ngày | **-2 ngày** |
| Core Engine (C++) | 9 ngày | 7 ngày | **+2 ngày** |
| Qt6 GUI | 8 ngày | 6 ngày | **+2 ngày** |
| Python Analysis | 0.5 ngày | 1 ngày | **-0.5 ngày** |
| Buffer/Polish/CV | 2.5 ngày | 2 ngày | +0.5 ngày |

---

## TUẦN 1 (10/8 – 16/8): Protocol + Sensor Sim (nhanh gọn) + bắt đầu Core Engine sớm

### Ngày 1 – CN 10/8 
- Setup repo, môi trường, thiết kế `PROTOCOL.md` 

### Ngày 2 – T2 11/8
- Viết `sensor-sim/simulator.py`: **gộp luôn** phần "1 target" và "nhiều target + scenario.json" trong 1 ngày (trước đây tách 2 ngày). Không cần làm đẹp, không cần random walk phức tạp — chỉ cần 3–5 target với quỹ đạo constant-velocity/constant-turn, đủ dữ liệu thật để test C++.
- **Deliverable:** Python phát UDP ổn định nhiều target, có file scenario tối giản.

### Ngày 3 – T3 12/8
- C++ Receiver đơn luồng: nhận, parse, in console.
- **Mới thêm (do chọn Phương án A - tọa độ cực):** viết class `CoordinateConverter::polarToCartesian()` chuyển (range, azimuth, elevation) → (x, y, z). Viết kèm 1 unit test nhỏ ngay (dùng ví dụ tính tay đã chuẩn bị ở bước thiết kế protocol) để verify công thức đúng trước khi tích hợp vào pipeline.
- **Deliverable:** nhận đúng dữ liệu Python gửi (dạng polar) + convert đúng ra Cartesian, khớp với giá trị tính tay.

### Ngày 4 – T4 13/8
- Chuyển sang **multithreading**: receiver thread + processing thread qua queue (mutex + condition_variable).
- Đo latency bằng `std::chrono`.
- **Deliverable:** log latency, chạy `-fsanitize=thread` không lỗi.

### Ngày 5 – T5 14/8
- Class `Track` (`shared_ptr`) + `TrackManager`, cơ chế stale/lost.
- Bắt đầu: **custom Logger class** — viết 1 lớp logging đơn giản (ghi console + file, có level DEBUG/INFO/WARN) dùng xuyên suốt Core Engine thay vì `std::cout` rải rác. Đây là chi tiết nhỏ nhưng dân C++ chuyên nghiệp luôn làm, đáng để show trong code review.
- **Deliverable:** TrackManager hoạt động + Logger tích hợp.

### Ngày 6 – T6 15/8
- **Config parser**: dùng thư viện nhẹ (`nlohmann/json` hoặc `yaml-cpp`) đọc `config.json` (port, tần số, ngưỡng cảnh báo) thay vì hardcode. Đây chính là phần thân của `ConfigManager` (Singleton) — làm sớm để phần còn lại của Core Engine đọc config từ đây, tránh sửa lại nhiều lần.
- **Deliverable:** Core Engine đọc toàn bộ tham số từ file config, không hardcode.

### Ngày 7 – T7 16/8 (chốt tuần)
- Buffer + review. Checkpoint: pipeline chạy ổn, có Logger + Config, sẵn sàng vào thuật toán.

---

## TUẦN 2 (17/8 – 24/8): Core Engine — thuật toán + kiến trúc sâu

### Ngày 8 – CN 17/8
- Ring Buffer + unit test (Google Test/Catch2). 

### Ngày 9 – T2 18/8
- Kalman Filter (constant velocity model). 

### Ngày 10 – T3 19/8
- Linear baseline + ghi CSV log.

### Ngày 11 – T4 20/8
- Threat Prioritization Module. 

### Ngày 12 – T5 21/8
- Observer (Event Bus) + Factory (Target profile).
- **Mới thêm:** thiết kế Event Bus dùng **abstract interface** (`IEventListener`) thay vì callback thô — chuẩn bị sẵn để Qt GUI ngày sau implement interface này, tạo sự tách bạch rõ ràng Core/UI (đáng nói trong phỏng vấn về Dependency Inversion Principle).
- **Deliverable:** Core Engine phát event qua interface chuẩn, chưa cần Qt vẫn test được bằng 1 listener console giả.

### Ngày 13 – T6 22/8
- **Thử nghiệm lock-free queue**: dùng `std::atomic` cài 1 SPSC (single-producer single-consumer) lock-free ring buffer đơn giản cho đường dữ liệu network → processing, so sánh hiệu năng (latency) với bản mutex-based ở ngày 4.
- **Deliverable:** bảng so sánh latency mutex-queue vs lock-free-queue.

### Ngày 14 – T7 23/8
- Unit test đầy đủ hơn cho TrackManager/ThreatScoring, Valgrind kiểm tra leak.

### Ngày 15 – CN 24/8 (chốt tuần, +1 ngày so với bản cũ)
- Buffer/refactor Core Engine, dọn code sạch trước khi bước sang Qt.
- **Checkpoint bắt buộc:** Core Engine hoàn chỉnh, chạy headless, Logger + Config + Event Bus interface + Lock-free benchmark + 0 leak.

---

## TUẦN 3 (25/8 – 31/8): Qt6 GUI — đầu tư sâu

### Ngày 16 – T2 25/8
- Setup Qt5 project, kết nối build với Core Engine.
- **Kỹ thuật quan trọng cần làm đúng ngay từ đầu:** bridge giữa `std::thread` (Core Engine) và Qt event loop (GUI thread) — dùng `QObject::connect` với `Qt::QueuedConnection`, hoặc `QMetaObject::invokeMethod`, để đảm bảo cập nhật UI luôn chạy trên main thread (Qt không cho phép update widget từ thread khác).
- **Deliverable:** Core Engine event → Qt slot chạy đúng trên main thread, verify bằng `QThread::currentThread()` in log.

### Ngày 17 – T3 26/8
- PPI Display tĩnh (`QGraphicsView`/`QPainter`).

### Ngày 18 – T4 27/8
- PPI Display động (30+ FPS) + màu theo threat level + vệt đuôi từ Ring Buffer.

### Ngày 19 – T5 28/8
- Control Panel: `QTableView` + `QAbstractTableModel` custom, filter/sort.

### Ngày 20 – T6 29/8
- **Settings Dialog:** form Qt cho phép chỉnh tham số runtime (ngưỡng cảnh báo, tần số cập nhật) — ghi lại vào Config Manager, minh họa 2 chiều UI ↔ Core.
- **Alert Log Panel:** danh sách các sự kiện threat-level-changed dạng log, có timestamp — dùng `QListView`.
- **QSS Styling:** áp 1 theme tối giản (dark theme) cho toàn bộ app bằng QSS — nâng cấp cảm giác "sản phẩm thật" khi demo/quay video, ấn tượng hơn nhiều so với Qt mặc định.
- **Deliverable:** GUI có 3 khu vực (PPI, Control Panel, Alert Log) + Settings Dialog + theme riêng.

### Ngày 21 – T7 30/8
- Script Python rút gọn: đọc CSV, tính RMSE Kalman vs Linear bằng Pandas, xuất 1 biểu đồ Matplotlib (PNG), không làm notebook.
- **Deliverable:** `analysis-tool/analyze.py` chạy 1 lệnh ra 1 con số RMSE + 1 hình.

### Ngày 22 – CN 31/8
- Test tích hợp toàn hệ thống 15+ phút, sửa bug, Valgrind lần cuối cho cả Core + GUI.
- **Checkpoint bắt buộc:** demo end-to-end mượt, ổn định.

---

## BUFFER (01/9): Hoàn thiện & nộp

### Ngày 23 – T2 01/9 (deadline)
- README + video demo (2–3 phút, nhấn mạnh: multithreading, Kalman, Qt architecture, dark theme UI).
- Chốt bullet CV bằng số liệu thật (latency mutex vs lock-free, FPS thực đo, RMSE thực đo).

---

## Cập nhật bảng theo dõi

| Ngày | Task chính | Trạng thái |
|---|---|---|
| 10/8 | Setup + Protocol | ☐ |
| 11/8 | Sensor Sim (gộp, tối giản) | ☐ |
| 12/8 | C++ Receiver đơn luồng | ☐ |
| 13/8 | Multithreading receiver + latency | ☐ |
| 14/8 | TrackManager + Logger | ☐ |
| 15/8 | Config parser (JSON/YAML) | ☐ |
| 16/8 | Checkpoint tuần 1 | ☐ |
| 17/8 | Ring Buffer + unit test | ☐ |
| 18/8 | Kalman Filter | ☐ |
| 19/8 | Linear baseline + CSV | ☐ |
| 20/8 | Threat Prioritization | ☐ |
| 21/8 | Observer + Factory (interface-based) | ☐ |
| 22/8 | Lock-free queue benchmark | ☐ |
| 23/8 | Unit test + Valgrind | ☐ |
| 24/8 | Checkpoint tuần 2 | ☐ |
| 25/8 | Qt setup + thread-bridge đúng chuẩn | ☐ |
| 26/8 | PPI tĩnh | ☐ |
| 27/8 | PPI động + màu threat | ☐ |
| 28/8 | Control Panel | ☐ |
| 29/8 | Settings Dialog + Alert Log + QSS theme | ☐ |
| 30/8 | Python analysis script (rút gọn) | ☐ |
| 31/8 | Test tích hợp toàn hệ thống | ☐ |
| 1/9 | README| ☐ |

---

## Cập nhật danh sách cắt giảm khi thiếu thời gian

Nếu trễ tiến độ, cắt theo thứ tự — **ưu tiên giữ mọi thứ liên quan C++/Qt, cắt trước phần phụ:**

1. Cắt trước: QSS dark theme (đẹp nhưng không bắt buộc). Nếu cực kỳ gấp, có thể fallback: Sensor Simulator gửi thẳng Cartesian thay vì polar (bỏ bước convert) — nhưng ưu tiên giữ vì đây là điểm nhấn phỏng vấn tốt, chỉ cắt nếu thực sự bí thời gian ở tuần 1.
2. Cắt tiếp: Settings Dialog (giữ Alert Log vì dễ demo nguy cơ hơn).
3. Cắt tiếp: Lock-free queue benchmark (giữ bản mutex-based là đủ).
4. Cắt tiếp: Python analysis script → chỉ cần 1-2 con số RMSE in ra console, bỏ luôn phần vẽ biểu đồ.
5. **KHÔNG cắt:** Multithreading + thread-bridge Qt (lõi kỹ thuật quan trọng nhất).
6. **KHÔNG cắt:** Kalman Filter.
7. **KHÔNG cắt:** PPI Display động + Control Panel (phần demo trực quan nhất).

---

## Cập nhật hướng CV (nhấn C++/Qt mạnh hơn)

Thêm/nhấn các bullet mới:
- Thiết kế kiến trúc Event-Driven giữa Core Engine (C++) và Qt6 GUI thông qua interface trừu tượng (`IEventListener`) và `Qt::QueuedConnection`, đảm bảo cập nhật UI an toàn giữa các thread.
- Benchmark và so sánh hiệu năng giữa mutex-based queue và lock-free SPSC queue (`std::atomic`) cho đường truyền dữ liệu real-time.
- Xây dựng GUI hoàn chỉnh với Qt6 (QGraphicsView/QPainter, custom QAbstractTableModel, QSS theming) gồm màn hình radar động, control panel, settings dialog và alert log — theo kiến trúc MVC.
