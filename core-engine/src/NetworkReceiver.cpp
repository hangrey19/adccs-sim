#include "NetworkReceiver.h"
#include <cstring>
#include <cstdio>
#include <cerrno>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

NetworkReceiver::NetworkReceiver(uint16_t port)
    : sockfd_(-1), port_(port) {}

NetworkReceiver::~NetworkReceiver() {
    if (sockfd_ >= 0) {
        close(sockfd_);
    }
}

bool NetworkReceiver::init() {
    sockfd_ = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd_ < 0) {
        perror("[NetworkReceiver] socket() failed");
        return false;
    }

    // Dat timeout cho recvfrom() - QUAN TRONG cho graceful shutdown: neu khong
    // co timeout, recvfrom() block VO HAN, thread nhan mang khong bao gio
    // "tinh day" de kiem tra co ban shutdown flag hay khong, du chuong trinh
    // da duoc yeu cau dung (Ctrl+C). Voi timeout 200ms, thread toi da cho
    // them 200ms truoc khi thoat sach - danh doi hop ly.
    timeval tv{};
    tv.tv_sec = 0;
    tv.tv_usec = 200000;  // 200ms
    if (setsockopt(sockfd_, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) < 0) {
        perror("[NetworkReceiver] setsockopt(SO_RCVTIMEO) failed");
        // Khong return false - van co the hoat dong, chi la khong co timeout,
        // chi anh huong toc do shutdown, khong anh huong tinh dung dan.
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port_);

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
        // EAGAIN/EWOULDBLOCK = het timeout (SO_RCVTIMEO), KHONG phai loi that -
        // xay ra binh thuong moi 200ms khi khong co packet nao den. Chi in loi
        // that su, tranh spam console luc he thong dang ranh.
        if (errno != EAGAIN && errno != EWOULDBLOCK) {
            perror("[NetworkReceiver] recvfrom() failed");
        }
        return false;
    }

    if (static_cast<size_t>(bytesReceived) != sizeof(TargetPacket)) {
        fprintf(stderr, "[NetworkReceiver] Unexpected packet size: %zd bytes (expected %zu)\n",
                bytesReceived, sizeof(TargetPacket));
        return false;
    }

    return true;
}
