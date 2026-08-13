#pragma once
#include "TargetPacket.h"
#include <cstdint>

// NetworkReceiver: boc mot lop tren POSIX UDP socket
// Can goi dung cach trong main.cpp

class NetworkReceiver
{
public:
    explicit NetworkReceiver(uint16_t port);
    ~NetworkReceiver();

    // Khong cho copy (socket la resource, copy se gay double-close)
    NetworkReceiver(const NetworkReceiver&) = delete;
    NetworkReceiver& operator=(const NetworkReceiver&) = delete;

    // Mo socket + bind vao port. Tra ve false neu that bai (vi du port dang bi chiem)

    bool init();

    // BLOCKING - dung chuong trinh tai day cho den khi co 1 packet den
    // Tra ve false neu doc du lieu that bai hoac kich thuoc khong dung 33 bytes
    // Neu thanh cong -> ghi vao outPacket (chua validate checksum) - viec goi validatePacket() la trach nhiem cua ma goi ham nay
    bool receivePacket(TargetPacket& outPacket);

private:
    int sockfd_;
    uint16_t port_;
};
