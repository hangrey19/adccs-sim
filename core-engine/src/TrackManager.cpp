#include "TrackManager.h"
#include "Logger.h"

TrackManager::TrackManager(EventBus& eventBus, std::chrono::milliseconds staleTimeout)
    : staleTimeout_(staleTimeout), eventBus_(eventBus) {}

void TrackManager::updateTrack(uint32_t trackId, const CartesianPos& pos, float rcs_m2) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto now = std::chrono::steady_clock::now();

    auto it = tracks_.find(trackId);
    if (it == tracks_.end()) {
        auto track = std::make_shared<Track>(trackId, pos, rcs_m2, now);
        track->processMeasurement(pos, rcs_m2, now, threatScorer_);
        tracks_[trackId] = track;

        Logger::instance().info("New track created: id=" + std::to_string(trackId));
        eventBus_.publishTrackCreated(trackId);
    } else {
        ThreatLevel oldLevel = it->second->getThreatLevel();
        it->second->processMeasurement(pos, rcs_m2, now, threatScorer_);
        ThreatLevel newLevel = it->second->getThreatLevel();

        if (newLevel != oldLevel) {
            Logger::instance().info("Threat level changed: id=" + std::to_string(trackId) +
                                     " " + ThreatScorer::levelToString(oldLevel) + " -> " +
                                     ThreatScorer::levelToString(newLevel));
            eventBus_.publishThreatLevelChanged(trackId, newLevel);
        }
    }
}

std::vector<uint32_t> TrackManager::checkStaleTracks() {
    std::lock_guard<std::mutex> lock(mutex_);
    auto now = std::chrono::steady_clock::now();
    std::vector<uint32_t> lostIds;

    for (auto it = tracks_.begin(); it != tracks_.end(); ) {
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
            now - it->second->getLastUpdateTime());

        if (elapsed > staleTimeout_) {
            uint32_t id = it->first;
            lostIds.push_back(id);
            Logger::instance().warn("Track lost (timeout): id=" + std::to_string(id));
            it = tracks_.erase(it);

            eventBus_.publishTrackLost(id);  // publish SAU khi da erase khoi map,
                                              // tranh listener truy cap lai track vua xoa
        } else {
            ++it;
        }
    }

    return lostIds;
}

size_t TrackManager::getActiveTrackCount() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return tracks_.size();
}

std::shared_ptr<Track> TrackManager::getTrack(uint32_t trackId) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = tracks_.find(trackId);
    return (it != tracks_.end()) ? it->second : nullptr;
}

std::vector<std::shared_ptr<Track>> TrackManager::getAllTracks() const {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<std::shared_ptr<Track>> result;
    result.reserve(tracks_.size());
    for (const auto& pair : tracks_) {
        result.push_back(pair.second);
    }
    return result;
}
