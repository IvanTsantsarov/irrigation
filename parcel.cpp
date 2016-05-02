#include <QFont>
#include <QFontMetrics>
#include <QPen>

#include "parcel.h"

Parcel::Parcel(QGraphicsPathItem* item, QGraphicsTextItem* itemText, QObject *parent)
    : QObject(parent)
{
    mItemParcel = item;
    mItemText = itemText;

    //mItemParcel->setFlag(QGraphicsItem::ItemIsSelectable, true );
    mItemParcel->setFlag(QGraphicsItem::ItemIsFocusable, true );

    QRectF r = mItemParcel->boundingRect();

    // ignore rotation and etc of the path item
    QPointF tl = mItemParcel->mapToScene(r.topLeft());
    QPointF br = mItemParcel->mapToScene(r.bottomRight());

    QFontMetrics fm(mItemText->font());

    QPointF offs = QPointF(tl.x() + (br.x() - tl.x() - fm.width(mItemText->toPlainText())) * 0.5f, tl.y() + (br.y() - tl.y()) * 0.5f);
    mItemText->setPos(offs);

    // set inverted color
    QColor col = mItemParcel->brush().color();
    QColor hsl = col.toHsl();

    col = QColor::fromHsl(hsl.hue(), hsl.saturation(), 220);
    mItemText->setDefaultTextColor(col);

    col = QColor::fromHsl(hsl.hue(), hsl.saturation(), hsl.lightness() > 80 ? 80 : hsl.lightness());
    mItemParcel->setBrush(col);

    // QColor(255 - col.red(), 255-col.green(), 255 - col.blue())

    select(false);
}

void Parcel::select(bool is)
{
    mIsSelected = is;
    QFont font = mItemText->font();
    font.setStyleHint(QFont::AnyStyle, QFont::PreferAntialias);
    font.setBold(is);
    font.setItalic(!is);
    mItemText->setFont(font);

    mItemParcel->setZValue(is ? Z_FRONT : Z_BACK);
    mItemText->setZValue(is ? Z_FRONT + 1 : Z_BACK + 1);

    QPen pen(is ? COLOR_SELECT : COLOR_BACK, is ? 4 : 1);
    mItemParcel->setPen(pen);


    mItemText->setPlainText( is ? mItemText->toPlainText().toUpper() : mItemText->toPlainText().toLower() );
}

