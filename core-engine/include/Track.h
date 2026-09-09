#pragma once
#include "CoordinateConverter.h"
#include "KalmanFilter.h"
#include "ThreatScorer.h"
#include "TargetFactory.h"
#include <cstdint>
#include <chrono>

enum class TrackState { ACTIVE, LOST };

// Track - dai dien 1 muc tieu dang theo doi
class Track {
public:
    Track(uint32_t trackId, const CartesianPos& pos, float rcs_m2,
          std::chrono::steady_clock::time_point updateTime);

    // Goi khi co measurement moi: chay predict+update Kalman, tinh lai threat.
    void processMeasurement(const CartesianPos& measuredPos, float rcs_m2,
                             std::chrono::steady_clock::time_point updateTime,
                             const ThreatScorer& scorer);

    uint32_t getTrackId() const { return trackId_; }
    CartesianPos getFilteredPosition() const { return kalman_.getState().position; }
    CartesianPos getFilteredVelocity() const { return kalman_.getState().velocity; }
    CartesianPos getRawPosition() const { return rawPosition_; }
    float getRcs() const { return rcs_m2_; }
    TrackState getState() const { return state_; }
    ThreatLevel getThreatLevel() const { return currentThreat_.level; }
    ThreatAssessment getThreatAssessment() const { return currentThreat_; }
    TargetProfile getProfile() const { return profile_; }
    std::chrono::steady_clock::time_point getLastUpdateTime() const { return lastUpdateTime_; }

    void markLost() { state_ = TrackState::LOST; }

private:
    uint32_t trackId_;
    CartesianPos rawPosition_;     // vi tri THO (chua qua Kalman) - de so sanh/debug
    float rcs_m2_;
    TrackState state_;
    std::chrono::steady_clock::time_point lastUpdateTime_;

    KalmanFilter3D kalman_;
    ThreatAssessment currentThreat_;
    TargetProfile profile_;
    bool hasProcessedFirstMeasurement_;
};
