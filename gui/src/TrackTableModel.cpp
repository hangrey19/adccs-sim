#include "TrackTableModel.h"
#include "ThreatScorer.h"
#include "TargetFactory.h"
#include <QColor>
#include <cmath>

TrackTableModel::TrackTableModel(QObject* parent) : QAbstractTableModel(parent) {}

int TrackTableModel::rowCount(const QModelIndex& /*parent*/) const {
    return static_cast<int>(tracks_.size());
}

int TrackTableModel::columnCount(const QModelIndex& /*parent*/) const {
    return 5;  // ID, Distance, Speed, Threat, Profile
}

QVariant TrackTableModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || index.row() >= static_cast<int>(tracks_.size())) {
        return QVariant();
    }

    const auto& track = tracks_[static_cast<size_t>(index.row())];
    ThreatAssessment threat = track->getThreatAssessment();
    CartesianPos vel = track->getFilteredVelocity();
    float speed = std::sqrt(vel.x * vel.x + vel.y * vel.y + vel.z * vel.z);

    if (role == Qt::DisplayRole) {
        switch (index.column()) {
            case 0: return static_cast<uint>(track->getTrackId());
            case 1: return QString::number(threat.distanceToOrigin_m, 'f', 0) + " m";
            case 2: return QString::number(speed, 'f', 1) + " m/s";
            case 3: return QString(ThreatScorer::levelToString(threat.level));
            case 4: return QString(TargetFactory::profileToString(track->getProfile()));
            default: return QVariant();
        }
    }

    if (role == Qt::BackgroundRole && index.column() == 3) {
        switch (threat.level) {
            case ThreatLevel::HIGH:   return QColor(200, 60, 60);
            case ThreatLevel::MEDIUM: return QColor(200, 160, 60);
            case ThreatLevel::LOW:    return QColor(60, 140, 60);
        }
    }

    return QVariant();
}

QVariant TrackTableModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal) {
        return QVariant();
    }
    switch (section) {
        case 0: return "ID";
        case 1: return "Distance";
        case 2: return "Speed";
        case 3: return "Threat";
        case 4: return "Profile";
        default: return QVariant();
    }
}

void TrackTableModel::updateTracks(const std::vector<std::shared_ptr<Track>>& tracks) {
    // beginResetModel()/endResetModel(): bao Qt "toan bo du lieu co the da doi",
    // Qt se tu ve lai QTableView. Don gian nhung it toi uu hon (mat selection,
    // scroll position) so voi cap nhat tung dong rieng le - chap nhan duoc voi
    // quy mo vai chuc track cua demo nay.
    beginResetModel();
    tracks_ = tracks;
    endResetModel();
}
