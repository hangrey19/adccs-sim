"""
Script tam thoi CHI DE TU TEST — kiem tra simulator.py gui dung du lieu
truoc khi ban viet C++ receiver (Ngay 3). Khong phai deliverable chinh thuc,
co the xoa sau khi C++ receiver hoat dong.

Chay: python3 debug_listener.py
"""

import socket
import struct
import math

PACKET_FORMAT = "<IQfffffB"
PACKET_SIZE = struct.calcsize(PACKET_FORMAT)


def compute_checksum(payload: bytes) -> int:
    cs = 0
    for b in payload:
        cs ^= b
    return cs


def main():
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sock.bind(("127.0.0.1", 9999))
    print(f"[debug-listener] Listening on 127.0.0.1:9999 "
          f"(expect {PACKET_SIZE} bytes/packet)")

    while True:
        data, addr = sock.recvfrom(1024)

        if len(data) != PACKET_SIZE:
            print(f"[!] Unexpected size: {len(data)} bytes (expected {PACKET_SIZE})")
            continue

        track_id, ts, r, az, el, rr, rcs, checksum = struct.unpack(PACKET_FORMAT, data)

        # Verify checksum
        payload = data[:-1]
        expected = compute_checksum(payload)
        checksum_ok = "OK" if expected == checksum else "MISMATCH!"

        print(f"track_id={track_id} range={r:8.1f}m "
              f"az={math.degrees(az):6.1f}deg el={math.degrees(el):6.1f}deg "
              f"range_rate={rr:6.1f}m/s rcs={rcs:.1f}m2 "
              f"checksum={checksum_ok}")


if __name__ == "__main__":
    main()
