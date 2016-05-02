#ifndef PARCEL_H
#define PARCEL_H

#include <QObject>
#include <QGraphicsTextItem>
#include <QGraphicsPathItem>

#include "common.h"

#define parcelFromPathItem(PathItem) qv2ptr(Parcel, (PathItem)->data(DATA_KEY_PARCEL))

class Parcel : public QObject
{
    Q_OBJECT

    bool mIsSelected = false;
    QGraphicsPathItem* mItemParcel = NULL;
    QGraphicsTextItem* mItemText = NULL;

public:
    explicit Parcel(QGraphicsPathItem* item, QGraphicsTextItem* itemText, QObject *parent = 0);

    inline bool isSelected(){ return mIsSelected; }
    inline QGraphicsPathItem* itemParcel(){ return mItemParcel; }
    inline QGraphicsTextItem* itemText(){ return mItemText; }

    void select(bool is);

signals:

public slots:
};

#endif // PARCEL_H
