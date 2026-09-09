#include "PpiWidget.h"
#include "ThreatScorer.h"
#include <QPainter>
#include <QPen>
#include <QBrush>
#include <QPalette>
#include <cmath>
#include <algorithm>

PpiWidget::PpiWidget(QWidget* parent) : QWidget(parent), maxRange_m_(10000.0f) {
    setMinimumSize(400, 400);

    // Nen toi mau xanh la dam - giong man hinh radar CRT truyen thong
    setAutoFillBackground(true);
    QPalette pal = palette();
    pal.setColor(QPalette::Window, QColor(8, 18, 8));
    setPalette(pal);
}

void PpiWidget::updateTracks(const std::vector<std::shared_ptr<Track>>& tracks) {
    tracks_ = tracks;
    update();  // yeu cau Qt goi lai paintEvent() o lan lap event loop tiep theo
}

void PpiWidget::paintEvent(QPaintEvent* /*event*/) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    int w = width();
    int h = height();
    int cx = w / 2;
    int cy = h / 2;
    int maxRadiusPx = std::min(w, h) / 2 - 25;
    if (maxRadiusPx < 10) maxRadiusPx = 10;

    float scale = static_cast<float>(maxRadiusPx) / maxRange_m_;  // pixel / met

    // --- Ve vong tron khoang cach (range rings) ---
    painter.setPen(QPen(QColor(30, 90, 30), 1));
    const int numRings = 5;
    for (int i = 1; i <= numRings; ++i) {
        int r = maxRadiusPx * i / numRings;
        painter.drawEllipse(QPoint(cx, cy), r, r);
    }

    // --- Ve truc Bac-Nam, Dong-Tay ---
    painter.drawLine(cx - maxRadiusPx, cy, cx + maxRadiusPx, cy);
    painter.drawLine(cx, cy - maxRadiusPx, cx, cy + maxRadiusPx);

    // --- Nhan huong (quy uoc: y=Bac len tren man hinh, x=Dong sang phai) ---
    painter.setPen(QColor(70, 160, 70));
    painter.drawText(cx - 5, cy - maxRadiusPx - 8, "N");
    painter.drawText(cx - 5, cy + maxRadiusPx + 18, "S");
    painter.drawText(cx + maxRadiusPx + 8, cy + 5, "E");
    painter.drawText(cx - maxRadiusPx - 18, cy + 5, "W");

    // --- Tram quan sat (tam man hinh) ---
    painter.setBrush(QColor(200, 200, 200));
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(QPoint(cx, cy), 4, 4);

    // --- Ve tung track ---
    for (const auto& track : tracks_) {
        CartesianPos pos = track->getFilteredPosition();  // dung vi tri DA LOC (Kalman),
                                                             // khong dung raw - the hien
                                                             // gia tri thuc te cua bo loc

        // x=Dong -> sang PHAI (+), y=Bac -> LEN TREN (truc Qt huong xuong,
        // nen phai TRU di, khong phai cong)
        int px = cx + static_cast<int>(pos.x * scale);
        int py = cy - static_cast<int>(pos.y * scale);

        ThreatLevel level = track->getThreatLevel();
        QColor color;
        switch (level) {
            case ThreatLevel::HIGH:   color = QColor(230, 60, 60);  break;
            case ThreatLevel::MEDIUM: color = QColor(230, 180, 60); break;
            case ThreatLevel::LOW:    color = QColor(60, 210, 60);  break;
        }

        painter.setBrush(color);
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(QPoint(px, py), 5, 5);

        painter.setPen(color);
        painter.drawText(px + 8, py - 8, QString("T%1").arg(track->getTrackId()));
    }
}
