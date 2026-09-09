#pragma once
#include "Track.h"
#include "ThreatScorer.h"
#include "EventBus.h"
#include <map>
#include <memory>
#include <mutex>
#include <vector>
#include <chrono>

// TrackManager: quan ly toan bo cac Track dang hoat dong.

class TrackManager {
public:
    explicit TrackManager(EventBus& eventBus,
                           std::chrono::milliseconds staleTimeout = std::chrono::milliseconds(2000));

    void updateTrack(uint32_t trackId, const CartesianPos& pos, float rcs_m2);
    std::vector<uint32_t> checkStaleTracks();

    size_t getActiveTrackCount() const;
    std::shared_ptr<Track> getTrack(uint32_t trackId) const;
    std::vector<std::shared_ptr<Track>> getAllTracks() const;

private:
    mutable std::mutex mutex_;
    std::map<uint32_t, std::shared_ptr<Track>> tracks_;
    std::chrono::milliseconds staleTimeout_;
    ThreatScorer threatScorer_;
    EventBus& eventBus_;
};
