"""
ADCCS-Sim — Sensor Simulator
Mo phong nhieu muc tieu chuyen dong (Cartesian), convert sang toa do cuc
(range, azimuth, elevation, range_rate) va gui qua UDP theo dinh dang
TargetPacket dinh nghia trong docs/PROTOCOL.md.

Quy uoc: x = Dong (East), y = Bac (North), z = Len (Up)
         azimuth = 0 tai Bac, tang theo chieu kim dong ho
"""

import json
import math
import random
import socket
import struct
import sys
import time
from dataclasses import dataclass, field

# Phai khop chinh xac voi docs/PROTOCOL.md
PACKET_FORMAT = "<IQfffffB"
PACKET_SIZE = struct.calcsize(PACKET_FORMAT)


def compute_checksum(payload: bytes) -> int:
    """XOR toan bo byte — phai khop voi computeChecksum() ben C++."""
    cs = 0
    for b in payload:
        cs ^= b
    return cs


def pack_target(track_id: int, timestamp_ms: int, range_m: float,
                azimuth_rad: float, elevation_rad: float,
                range_rate_ms: float, rcs_m2: float) -> bytes:
    payload = struct.pack("<IQfffff", track_id, timestamp_ms, range_m,
                           azimuth_rad, elevation_rad, range_rate_ms, rcs_m2)
    checksum = compute_checksum(payload)
    return payload + struct.pack("<B", checksum)


@dataclass
class Target:
    track_id: int
    x: float
    y: float
    z: float
    vx: float
    vy: float
    vz: float
    rcs_m2: float = 5.0
    motion_type: str = "constant_velocity"   # hoac "constant_turn"
    turn_rate_rad_s: float = 0.0             # chi dung khi constant_turn

    def update(self, dt: float) -> None:
        """Cap nhat vi tri theo mo hinh chuyen dong da chon."""
        if self.motion_type == "constant_turn":
            speed = math.hypot(self.vx, self.vy)
            # Luu y: heading noi bo nay CHI dung de xoay vector van toc,
            # KHONG can trung quy uoc azimuth truyen di (to_polar() da tu
            # quy doi dung quy uoc rieng). Dung atan2(vx, vy) don gian la du.
            heading = math.atan2(self.vx, self.vy)
            heading += self.turn_rate_rad_s * dt
            self.vx = speed * math.sin(heading)
            self.vy = speed * math.cos(heading)
        # constant_velocity: vx, vy, vz khong doi

        self.x += self.vx * dt
        self.y += self.vy * dt
        self.z += self.vz * dt

    def to_polar(self):
        """
        Bien doi NGUOC cua cong thuc trong PROTOCOL.md (quy uoc phao phong khong):
            range     = sqrt(x^2 + y^2 + z^2)
            azimuth   = atan2(x, -y)   (0 = Nam, tang NGUOC chieu kim dong ho)
            elevation = asin(z / range)
            range_rate = (x*vx + y*vy + z*vz) / range   (van toc chieu theo LOS)
        """
        r = math.sqrt(self.x ** 2 + self.y ** 2 + self.z ** 2)
        if r < 1e-6:
            return 0.0, 0.0, 0.0, 0.0

        azimuth = math.atan2(self.x, -self.y) % (2 * math.pi)
        elevation = math.asin(max(-1.0, min(1.0, self.z / r)))
        range_rate = (self.x * self.vx + self.y * self.vy + self.z * self.vz) / r

        return r, azimuth, elevation, range_rate


def load_scenario(path: str) -> list[Target]:
    with open(path, "r") as f:
        data = json.load(f)

    targets = []
    for t in data["targets"]:
        targets.append(Target(
            track_id=t["track_id"],
            x=t["x"], y=t["y"], z=t["z"],
            vx=t["vx"], vy=t["vy"], vz=t["vz"],
            rcs_m2=t.get("rcs_m2", 5.0),
            motion_type=t.get("motion_type", "constant_velocity"),
            turn_rate_rad_s=t.get("turn_rate_rad_s", 0.0),
        ))
    return targets


def main():
    import argparse
    parser = argparse.ArgumentParser(description="ADCCS-Sim Sensor Simulator")
    parser.add_argument("--scenario", default="scenario.json")
    parser.add_argument("--host", default="127.0.0.1")
    parser.add_argument("--port", type=int, default=9999)
    parser.add_argument("--rate", type=float, default=20.0, help="Hz")
    parser.add_argument("--loss-prob", type=float, default=0.0,
                         help="Xac suat mo phong mat goi (0.0 - 1.0)")
    parser.add_argument("--range-noise-std", type=float, default=0.0,
                         help="Do lech chuan nhieu do rang (met) - mo phong sai so radar that. "
                              "Vi du: --range-noise-std 5 (nhieu +-5m). Mac dinh 0 = khong nhieu.")
    parser.add_argument("--angle-noise-std-deg", type=float, default=0.0,
                         help="Do lech chuan nhieu do azimuth/elevation (do). "
                              "Mac dinh 0 = khong nhieu.")
    args = parser.parse_args()

    targets = load_scenario(args.scenario)
    print(f"[sensor-sim] Loaded {len(targets)} targets from {args.scenario}")
    print(f"[sensor-sim] Sending to {args.host}:{args.port} at {args.rate} Hz")
    print(f"[sensor-sim] TargetPacket size = {PACKET_SIZE} bytes (expect 33)")

    assert PACKET_SIZE == 33, "PACKET_SIZE khong khop voi PROTOCOL.md — kiem tra lai!"

    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    dt = 1.0 / args.rate
    packet_count = 0

    try:
        while True:
            loop_start = time.monotonic()
            timestamp_ms = int(time.time() * 1000)

            for target in targets:
                target.update(dt)
                r, az, el, rr = target.to_polar()

                # Them nhieu do gia lap (mo phong sai so radar THAT - khong co
                # radar nao do chinh xac tuyet doi). QUAN TRONG cho viec chung
                # minh gia tri cua Kalman Filter: neu du lieu hoan toan khong
                # nhieu, "lam muot" (Kalman) chi khien ket qua LECH khoi gia
                # tri chinh xac co san - phai co nhieu thi Kalman moi co "viec
                # de lam" (loc nhieu ra). Mac dinh 0 (tat) de giu tuong thich
                # nguoc voi cac lan test truoc (Ngay 2-12).
                if args.range_noise_std > 0:
                    r += random.gauss(0, args.range_noise_std)
                if args.angle_noise_std_deg > 0:
                    az += math.radians(random.gauss(0, args.angle_noise_std_deg))
                    el += math.radians(random.gauss(0, args.angle_noise_std_deg))

                if args.loss_prob > 0:
                    if random.random() < args.loss_prob:
                        continue  # mo phong mat goi — khong gui packet nay

                packet = pack_target(target.track_id, timestamp_ms,
                                      r, az, el, rr, target.rcs_m2)
                sock.sendto(packet, (args.host, args.port))
                packet_count += 1

            if packet_count % (len(targets) * int(args.rate)) < len(targets):
                # In trang thai moi ~1 giay 1 lan, khong spam console
                print(f"[sensor-sim] Sent {packet_count} packets | "
                      f"Target 0: range={targets[0].to_polar()[0]:.1f}m "
                      f"az={math.degrees(targets[0].to_polar()[1]):.1f}deg")

            elapsed = time.monotonic() - loop_start
            time.sleep(max(0.0, dt - elapsed))

    except KeyboardInterrupt:
        print(f"\n[sensor-sim] Stopped. Total packets sent: {packet_count}")
        sock.close()


if __name__ == "__main__":
    main()
