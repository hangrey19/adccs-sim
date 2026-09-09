#pragma once
#include <QMainWindow>
#include <QTimer>
#include <QListWidget>
#include <QTableView>
#include <thread>
#include <atomic>
#include "PpiWidget.h"
#include "TrackTableModel.h"
#include "QtEventListener.h"
#include "TrackManager.h"
#include "NetworkReceiver.h"
#include "EventBus.h"

// MainWindow - "Command Console". So huu toan bo vong doi cua Core Engine
// (NetworkReceiver, TrackManager, EventBus) VA cac widget hien thi. Day la
// diem GHEP NOI giua the gioi C++ thuan (Core Engine, khong biet Qt) va
// the gioi Qt (widget, signal/slot, event loop).
class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

protected:
    void closeEvent(QCloseEvent* event) override;

private slots:
    void onRefreshTimer();
    void onTrackCreatedUi(quint32 trackId);
    void onTrackLostUi(quint32 trackId);
    void onThreatLevelChangedUi(quint32 trackId, int newLevel);

private:
    void startEngine();
    void stopEngine();

    EventBus eventBus_;
    QtEventListener qtListener_;
    NetworkReceiver receiver_;
    TrackManager trackManager_;

    std::thread networkThread_;
    std::thread processingThread_;
    std::atomic<bool> running_;

    PpiWidget* ppiWidget_;
    QTableView* tableView_;
    TrackTableModel* tableModel_;
    QListWidget* alertLog_;
    QTimer* refreshTimer_;
};
