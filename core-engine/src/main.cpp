#include "NetworkReceiver.h"
#include "TargetPacket.h"
#include "CoordinateConverter.h"
#include <cstdio>

int main() {
    const uint16_t PORT = 9999;  // TODO: sau nay doc tu config.json (Ngay 6), tam thoi hardcode

    NetworkReceiver receiver(PORT);

    // TODO 1: Goi receiver.init(). Neu that bai, in loi va return 1.


    printf("[main] Core Engine started. Waiting for packets...\n");

    // TODO 2: Viet vong lap vo han (while(true)):
    //   a. Khai bao 1 bien TargetPacket packet;
    //   b. Goi receiver.receivePacket(packet) - neu that bai (tra ve false), dung "continue"
    //      de bo qua vong lap nay, thu nhan packet tiep theo (dung "return"/"break").
    //   c. Goi validatePacket(packet) (ham nay dinh nghia trong TargetPacket.h) -
    //      neu checksum sai, in canh bao va "continue" (bo qua packet loi, khong crash).
    //   d. Goi CoordinateConverter::polarToCartesian(...) voi 3 tham so tu packet
    //      (range_m, azimuth_rad, elevation_rad) de ra CartesianPos.
    //   e. In ra console: track_id, x, y, z (dung %.1f cho so thap phan de de doc)
    //
    // Goi y ve cach lay gia tri tu packet: packet.range_m, packet.azimuth_rad, v.v.
    // (ten field xem lai include/TargetPacket.h)


    return 0;
}