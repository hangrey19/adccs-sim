#pragma once
#include <QAbstractTableModel>
#include <vector>
#include <memory>
#include "Track.h"

class TrackTableModel : public QAbstractTableModel {
    Q_OBJECT
public:
    explicit TrackTableModel(QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation,
                         int role = Qt::DisplayRole) const override;

public slots:
    void updateTracks(const std::vector<std::shared_ptr<Track>>& tracks);

private:
    std::vector<std::shared_ptr<Track>> tracks_;
};
