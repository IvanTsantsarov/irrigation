#ifndef SCENE_H
#define SCENE_H

#include <QGraphicsScene>
#include <QSvgRenderer>
#include <QTimer>
#include <QGraphicsTextItem>
#include <QWheelEvent>
#include "common.h"

#define ZOOM_STEP 0.03f

class Scene : public QGraphicsScene
{
    Q_OBJECT

    typedef enum
    {
        None = 0,
        MoveTo,               // M
        LineTo,               // L
        HLineTo,              // H
        VLineTo,              // V
        CurveTo,              // C
        SCurveTo,             // S
        QBezierCurve,         // Q
        SQBezierCurveTo,      // T
        Arc,                  // A
        ClosePath             // Z
    } SvgPathMode;

    QSvgRenderer mSvg;
    QTimer mTimerBlink;


    QGraphicsTextItem* mMessage = NULL;
    float mMessageDuration = -1.0f;
    bool mMessageBlink = false;
    void showMessage(QString str, QColor col, float duration = -1.0f);
    QSize mSvgSize;
    float mZoom = 1.0f;
protected:

    void mousePressEvent ( QGraphicsSceneMouseEvent * mouseEvent );
    void mouseMoveEvent ( QGraphicsSceneMouseEvent * mouseEvent );
    void mouseReleaseEvent ( QGraphicsSceneMouseEvent * mouseEvent );
    void keyPressEvent ( QKeyEvent * keyEvent );
    void wheelEvent (QGraphicsSceneWheelEvent *event );

    void drawBackground(QPainter * painter, const QRectF & rect);



public:
    Scene();

    void showInfo(QString str);
    void showWarning(QString str);
    void showError(QString str);

    bool openMap(QString name);

    void onSizeChanged(QRect rect);


private slots:
    void onBlink();
    void focusChanged(QGraphicsItem *newFocusItem, QGraphicsItem *oldFocusItem, Qt::FocusReason reason);
};

#endif // SCENE_H
