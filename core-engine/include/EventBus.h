#pragma once
#include "Track.h"
#include "ThreatScorer.h"
#include <cstdint>
#include <vector>
#include <mutex>
#include <memory>

class IEventListener {
public:
    virtual ~IEventListener() = default;

    virtual void onTrackCreated(uint32_t trackId) = 0;
    virtual void onTrackLost(uint32_t trackId) = 0;
    virtual void onThreatLevelChanged(uint32_t trackId, ThreatLevel newLevel) = 0;
};

// EventBus - Observer pattern. Cac module xu ly (TrackManager, ThreatScorer)
// goi cac ham publish*() khi co su kien, EventBus phat lai cho MOI listener
// da dang ky - khong can biet listener la Qt widget hay console logger hay
// gi khac.
class EventBus {
public:
    void subscribe(IEventListener* listener) {
        std::lock_guard<std::mutex> lock(mutex_);
        listeners_.push_back(listener);
    }

    void unsubscribe(IEventListener* listener) {
        std::lock_guard<std::mutex> lock(mutex_);
        for (auto it = listeners_.begin(); it != listeners_.end(); ++it) {
            if (*it == listener) {
                listeners_.erase(it);
                break;
            }
        }
    }

    void publishTrackCreated(uint32_t trackId) {
        std::lock_guard<std::mutex> lock(mutex_);
        for (auto* listener : listeners_) {
            listener->onTrackCreated(trackId);
        }
    }

    void publishTrackLost(uint32_t trackId) {
        std::lock_guard<std::mutex> lock(mutex_);
        for (auto* listener : listeners_) {
            listener->onTrackLost(trackId);
        }
    }

    void publishThreatLevelChanged(uint32_t trackId, ThreatLevel newLevel) {
        std::lock_guard<std::mutex> lock(mutex_);
        for (auto* listener : listeners_) {
            listener->onThreatLevelChanged(trackId, newLevel);
        }
    }

private:
    std::mutex mutex_;
    std::vector<IEventListener*> listeners_;
};
