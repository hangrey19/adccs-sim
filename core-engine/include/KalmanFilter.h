#pragma once
#include "CoordinateConverter.h"

// KalmanFilter1D - Kalman Filter 2-state (vi tri, van toc) cho 1 truc.
// Model: constant velocity - gia dinh van toc khong doi giua 2 lan do, sai
// lech thuc te duoc hap thu qua process noise Q.
//
// State vector: [pos, vel]
// State transition F = [[1, dt], [0, 1]]  (pos_new = pos + vel*dt; vel_new = vel)
// Measurement model H = [1, 0]  (chi do duoc vi tri, khong do truc tiep van toc)

class KalmanFilter1D {
public:
    KalmanFilter1D(float initialPos, float initialVel, float processNoise, float measurementNoise)
        : pos_(initialPos), vel_(initialVel),
          P00_(1.0f), P01_(0.0f), P11_(1.0f),
          Q_(processNoise), R_(measurementNoise) {}

    // Predict step: du doan trang thai tai thoi diem tiep theo, TRUOC khi co
    // measurement moi. Do khong chac chan (P) tang len theo thoi gian.
    void predict(float dt) {
        pos_ = pos_ + vel_ * dt;
        // vel_ khong doi (dung gia dinh constant velocity)

        // P_new = F * P * F^T + Q  (khai trien tay cho ma tran 2x2 doi xung)
        float P00 = P00_, P01 = P01_, P11 = P11_;
        P00_ = P00 + 2.0f * dt * P01 + dt * dt * P11 + Q_;
        P01_ = P01 + dt * P11;
        P11_ = P11 + Q_;
    }

    // Update step: ket hop measurement moi vao uoc luong, dieu chinh CA vi tri
    // LAN van toc thong qua Kalman gain (K1 la phan giup van toc "hoc" duoc
    // tu do lech vi tri quan sat - day la phan bi thieu o ban dau).
    void update(float measurement) {
        float innovation = measurement - pos_;   // do lech giua do va du doan
        float S = P00_ + R_;                      // innovation covariance
        float K0 = P00_ / S;                      // Kalman gain cho vi tri
        float K1 = P01_ / S;                      // Kalman gain cho van toc

        pos_ += K0 * innovation;
        vel_ += K1 * innovation;

        float P00 = P00_, P01 = P01_, P11 = P11_;
        P00_ = (1.0f - K0) * P00;
        P01_ = (1.0f - K0) * P01;
        P11_ = P11 - K1 * P01;
    }

    float getPosition() const { return pos_; }
    float getVelocity() const { return vel_; }

private:
    float pos_, vel_;
    float P00_, P01_, P11_;  // ma tran hiep phuong sai 2x2 (doi xung: P01==P10)
    float Q_;                // process noise
    float R_;                // measurement noise
};

struct KalmanState {
    CartesianPos position;
    CartesianPos velocity;
};

// KalmanFilter3D - boc 3 KalmanFilter1D DOC LAP cho x, y, z. Hop ly vi trong
// constant velocity model, chuyen dong 3 truc khong tuong tac cheo nhau
// (x khong phu thuoc y/z) - tach doc lap giam do phuc tap ma khong mat chinh
// xac so voi ma tran 6x6 day du.
class KalmanFilter3D {
public:
    KalmanFilter3D(const CartesianPos& initialPos, float processNoise = 1.0f,
                   float measurementNoise = 25.0f)
        : fx_(initialPos.x, 0.0f, processNoise, measurementNoise),
          fy_(initialPos.y, 0.0f, processNoise, measurementNoise),
          fz_(initialPos.z, 0.0f, processNoise, measurementNoise) {}

    void predict(float dt) {
        fx_.predict(dt);
        fy_.predict(dt);
        fz_.predict(dt);
    }

    void update(const CartesianPos& measurement) {
        fx_.update(measurement.x);
        fy_.update(measurement.y);
        fz_.update(measurement.z);
    }

    KalmanState getState() const {
        return KalmanState{
            CartesianPos{fx_.getPosition(), fy_.getPosition(), fz_.getPosition()},
            CartesianPos{fx_.getVelocity(), fy_.getVelocity(), fz_.getVelocity()}
        };
    }

private:
    KalmanFilter1D fx_, fy_, fz_;
};
