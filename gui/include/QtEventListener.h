#pragma once
#include <QObject>
#include "EventBus.h"
class QtEventListener : public QObject, public IEventListener {
    Q_OBJECT
public:
    explicit QtEventListener(QObject* parent = nullptr) : QObject(parent) {}

    void onTrackCreated(uint32_t trackId) override {
        emit trackCreated(static_cast<quint32>(trackId));
    }
    void onTrackLost(uint32_t trackId) override {
        emit trackLost(static_cast<quint32>(trackId));
    }
    void onThreatLevelChanged(uint32_t trackId, ThreatLevel newLevel) override {
        emit threatLevelChanged(static_cast<quint32>(trackId), static_cast<int>(newLevel));
    }

signals:
    void trackCreated(quint32 trackId);
    void trackLost(quint32 trackId);
    void threatLevelChanged(quint32 trackId, int newLevel);
};
