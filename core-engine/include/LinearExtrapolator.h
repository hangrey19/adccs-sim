#pragma once
#include "CoordinateConverter.h"

// LinearExtrapolator - baseline DON GIAN de so sanh voi KalmanFilter3D.
// Khong co covariance/uncertainty, khong "loc nhieu" - chi tinh van toc
// bang cong thuc sai phan (finite difference) giua 2 lan do gan nhat,
// roi ngoai suy tuyen tinh cho lan du doan tiep theo.
//
// Muc dich: co 1 baseline "ngay tho" de dinh luong Kalman Filter thuc su
// cai thien duoc bao nhieu (RMSE) - neu Kalman khong tot hon baseline nay
// dang ke, viec dung Kalman se kho bien minh trong phong van.
class LinearExtrapolator {
public:
    explicit LinearExtrapolator(const CartesianPos& initialPos)
        : lastPos_(initialPos), velocity_{0.0f, 0.0f, 0.0f}, hasHistory_(false) {}

    // Goi khi co measurement moi - tinh van toc bang sai phan don gian:
    // v = (vi_tri_moi - vi_tri_cu) / dt
    void update(const CartesianPos& measurement, float dt) {
        if (hasHistory_ && dt > 1e-6f) {
            velocity_.x = (measurement.x - lastPos_.x) / dt;
            velocity_.y = (measurement.y - lastPos_.y) / dt;
            velocity_.z = (measurement.z - lastPos_.z) / dt;
        }
        lastPos_ = measurement;
        hasHistory_ = true;
    }

    // Du doan vi tri sau "dt" giay nua, dua tren van toc uoc luong gan nhat.
    CartesianPos predict(float dt) const {
        return CartesianPos{
            lastPos_.x + velocity_.x * dt,
            lastPos_.y + velocity_.y * dt,
            lastPos_.z + velocity_.z * dt
        };
    }

    CartesianPos getVelocity() const { return velocity_; }

private:
    CartesianPos lastPos_;
    CartesianPos velocity_;
    bool hasHistory_;
};
