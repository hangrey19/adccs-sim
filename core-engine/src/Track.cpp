#include "Track.h"

Track::Track(uint32_t trackId, const CartesianPos& pos, float rcs_m2,
             std::chrono::steady_clock::time_point updateTime)
    : trackId_(trackId), rawPosition_(pos), rcs_m2_(rcs_m2),
      state_(TrackState::ACTIVE), lastUpdateTime_(updateTime),
      kalman_(pos),  // khoi tao Kalman voi vi tri do dau tien, van toc gia dinh = 0
      currentThreat_{ThreatLevel::LOW, 0.0f, 0.0f, -1.0f},
      profile_(TargetFactory::classifyByRcs(rcs_m2)),
      hasProcessedFirstMeasurement_(false) {}

void Track::processMeasurement(const CartesianPos& measuredPos, float rcs_m2,
                                std::chrono::steady_clock::time_point updateTime,
                                const ThreatScorer& scorer) {
    rawPosition_ = measuredPos;
    rcs_m2_ = rcs_m2;
    profile_ = TargetFactory::classifyByRcs(rcs_m2);

    if (hasProcessedFirstMeasurement_) {
        float dt = std::chrono::duration<float>(updateTime - lastUpdateTime_).count();
        if (dt > 0.0f && dt < 5.0f) {  // gioi han tren tranh dt bat thuong (vi du sau khi bi treo lau)
            kalman_.predict(dt);
        }
    }
    kalman_.update(measuredPos);
    hasProcessedFirstMeasurement_ = true;

    lastUpdateTime_ = updateTime;
    state_ = TrackState::ACTIVE;

    KalmanState kfState = kalman_.getState();
    currentThreat_ = scorer.assess(kfState.position, kfState.velocity);
}
