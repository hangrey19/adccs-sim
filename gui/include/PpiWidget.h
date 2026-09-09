#pragma once
#include <QWidget>
#include <vector>
#include <memory>
#include "Track.h"

// PpiWidget - man hinh radar (Plan Position Indicator). Dung QWidget +
// paintEvent() voi QPainter thuan, KHONG dung QGraphicsView/QGraphicsScene -
// don gian hoa co chu dich: voi so luong track nho (vai chuc), ve lai toan
// bo moi frame bang QPainter don gian, de kiem soat, de hieu, khong can quan
// ly QGraphicsItem rieng le. QGraphicsView se dang gia hon khi so luong item
// lon (hang nghin) can toi uu z-order/culling tu dong - ngoai pham vi demo nay.
class PpiWidget : public QWidget {
    Q_OBJECT
public:
    explicit PpiWidget(QWidget* parent = nullptr);

public slots:
    // Goi tu MainWindow (qua QTimer polling, xem MainWindow::onRefreshTimer) -
    // CHAY TREN GUI THREAD, an toan de cap nhat va trigger ve lai.
    void updateTracks(const std::vector<std::shared_ptr<Track>>& tracks);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    std::vector<std::shared_ptr<Track>> tracks_;
    float maxRange_m_;
};
