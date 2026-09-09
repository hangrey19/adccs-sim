"""
ADCCS-Sim - Analysis script
Doc tracking_log.csv (sinh ra tu adccs_core), tinh RMSE cua Kalman Filter
so voi Linear Extrapolation baseline, xuat 1 bieu do PNG so sanh.

Chay: python3 analyze.py [duong_dan_toi_tracking_log.csv]
"""
import sys
import csv
import math
from collections import defaultdict


def load_csv(path):
    rows = []
    with open(path, "r") as f:
        reader = csv.DictReader(f)
        for row in reader:
            rows.append({k: float(v) if k != "track_id" else int(float(v))
                         for k, v in row.items()})
    return rows


def compute_rmse(rows):
    """
    RMSE duoc tinh giua RAW measurement (coi la "ground truth" quan sat duoc)
    va 2 phuong phap uoc luong: Kalman (filtered, sau fusion) va Linear
    (du doan thuan tuy, TRUOC khi thay measurement - xem ghi chu trong
    main.cpp ve gioi han cua cach so sanh nay).
    """
    sq_err_kalman = defaultdict(float)
    sq_err_linear = defaultdict(float)
    count = defaultdict(int)

    for row in rows:
        tid = row["track_id"]
        dx_k = row["raw_x"] - row["kalman_x"]
        dy_k = row["raw_y"] - row["kalman_y"]
        dz_k = row["raw_z"] - row["kalman_z"]
        sq_err_kalman[tid] += dx_k**2 + dy_k**2 + dz_k**2

        dx_l = row["raw_x"] - row["linear_pred_x"]
        dy_l = row["raw_y"] - row["linear_pred_y"]
        dz_l = row["raw_z"] - row["linear_pred_z"]
        sq_err_linear[tid] += dx_l**2 + dy_l**2 + dz_l**2

        count[tid] += 1

    results = {}
    for tid in count:
        rmse_kalman = math.sqrt(sq_err_kalman[tid] / count[tid])
        rmse_linear = math.sqrt(sq_err_linear[tid] / count[tid])
        results[tid] = (rmse_kalman, rmse_linear, count[tid])
    return results


def main():
    csv_path = sys.argv[1] if len(sys.argv) > 1 else "tracking_log.csv"

    try:
        rows = load_csv(csv_path)
    except FileNotFoundError:
        print(f"Khong tim thay file: {csv_path}")
        print("Chay adccs_core + simulator truoc de sinh ra tracking_log.csv")
        sys.exit(1)

    if not rows:
        print("File CSV rong, khong co du lieu de phan tich.")
        sys.exit(1)

    print(f"Da doc {len(rows)} dong tu {csv_path}\n")

    results = compute_rmse(rows)

    print(f"{'Track ID':<10} {'RMSE Kalman (m)':<18} {'RMSE Linear (m)':<18} {'So mau':<8}")
    print("-" * 56)
    total_kalman, total_linear, total_n = 0.0, 0.0, 0
    for tid, (rk, rl, n) in sorted(results.items()):
        print(f"{tid:<10} {rk:<18.3f} {rl:<18.3f} {n:<8}")
        total_kalman += rk * n
        total_linear += rl * n
        total_n += n

    if total_n > 0:
        print("-" * 56)
        print(f"{'TRUNG BINH':<10} {total_kalman/total_n:<18.3f} {total_linear/total_n:<18.3f} {total_n:<8}")

    # Ve bieu do neu co matplotlib (khong bat buoc - script van chay duoc,
    # chi in bang so lieu, neu matplotlib chua cai)
    try:
        import matplotlib
        matplotlib.use("Agg")  # khong can display, chi xuat file
        import matplotlib.pyplot as plt

        track_ids = sorted(results.keys())
        kalman_vals = [results[t][0] for t in track_ids]
        linear_vals = [results[t][1] for t in track_ids]

        x = range(len(track_ids))
        width = 0.35

        fig, ax = plt.subplots(figsize=(8, 5))
        ax.bar([i - width/2 for i in x], kalman_vals, width, label="Kalman Filter")
        ax.bar([i + width/2 for i in x], linear_vals, width, label="Linear Extrapolation")
        ax.set_xlabel("Track ID")
        ax.set_ylabel("RMSE (m)")
        ax.set_title("Kalman Filter vs Linear Extrapolation - RMSE so sanh")
        ax.set_xticks(list(x))
        ax.set_xticklabels([f"T{t}" for t in track_ids])
        ax.legend()
        ax.grid(axis="y", alpha=0.3)

        output_path = "rmse_comparison.png"
        fig.savefig(output_path, dpi=120, bbox_inches="tight")
        print(f"\nDa luu bieu do: {output_path}")
    except ImportError:
        print("\n(matplotlib chua duoc cai - bo qua ve bieu do, chi in bang so lieu o tren)")
        print("Cai bang: pip3 install matplotlib --break-system-packages")


if __name__ == "__main__":
    main()
