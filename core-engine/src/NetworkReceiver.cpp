#include "NetworkReceiver.h"
#include <cstring>
#include <cstdio>
#include <unistd.h>       // close()
#include <sys/socket.h>   // socket(), bind(), recvfrom()
#include <netinet/in.h>   // sockaddr_in, INADDR_ANY, htons()

NetworkReceiver::NetworkReceiver(uint16_t port)
    : sockfd_(-1), port_(port) {}

NetworkReceiver::~NetworkReceiver() {
    if (sockfd_ >= 0) {
        close(sockfd_);
    }
}

bool NetworkReceiver::init() {
    // socket(domain, type, protocol)
    //   AF_INET     = IPv4
    //   SOCK_DGRAM  = UDP (khac SOCK_STREAM la TCP)
    //   0           = tu chon protocol mac dinh cho SOCK_DGRAM (chinh la UDP)
    sockfd_ = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd_ < 0) {
        perror("[NetworkReceiver] socket() failed");
        return false;
    }

    // sockaddr_in: struct mo ta "dia chi + port" theo chuan IPv4
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;   // lang nghe tren MOI network interface cua may
    addr.sin_port = htons(port_);        // htons = "host to network short" - doi byte order
                                          // cua so port sang network byte order (big-endian).
                                          // Day la 1 trong so it cho PHAI doi endian, vi no
                                          // thuoc header IP/UDP chuan, khac voi payload du lieu
                                          // cua rieng ta (da ban ngay tren - payload khong can doi).

    // bind(): gan socket vao dia chi/port cu the
    if (bind(sockfd_, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        perror("[NetworkReceiver] bind() failed");
        close(sockfd_);
        sockfd_ = -1;
        return false;
    }

    printf("[NetworkReceiver] Listening on UDP port %u\n", port_);
    return true;
}

bool NetworkReceiver::receivePacket(TargetPacket& outPacket) {
    sockaddr_in senderAddr{};
    socklen_t senderAddrLen = sizeof(senderAddr);

    // recvfrom(): BLOCKING - cho den khi co du lieu.
    // Doc toi da sizeof(TargetPacket) byte vao vung nho cua outPacket.
    // Neu goi tin thuc te nho hon/lon hon, recvfrom tra ve so byte THUC SU nhan duoc.
    ssize_t bytesReceived = recvfrom(
        sockfd_,
        &outPacket, sizeof(outPacket),
        0,  // flags, khong can gi dac biet
        reinterpret_cast<sockaddr*>(&senderAddr), &senderAddrLen
    );

    if (bytesReceived < 0) {
        perror("[NetworkReceiver] recvfrom() failed");
        return false;
    }

    if (static_cast<size_t>(bytesReceived) != sizeof(TargetPacket)) {
        fprintf(stderr, "[NetworkReceiver] Unexpected packet size: %zd bytes (expected %zu)\n",
                bytesReceived, sizeof(TargetPacket));
        return false;
    }

    return true;
}