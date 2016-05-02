#include <QGraphicsSceneMouseEvent>
#include <QGraphicsView>

#include "scene.h"
#include "xml.h"
#include "common.h"
#include "parcel.h"


Scene::Scene()
{
    mMessage = addText("");
    QFont font = mMessage->font();
    font.setPointSize(MESSAGE_TEXT_SIZE);
    mMessage->setFont(font);
    mMessage->setFlag(QGraphicsItem::ItemIsSelectable, false );
    mMessage->setFlag(QGraphicsItem::ItemIsFocusable, false );
    mMessage->setFlag(QGraphicsItem::ItemIsFocusScope, false );


    connect(&mTimerBlink, SIGNAL(timeout()), this, SLOT(onBlink()));
    mTimerBlink.start(MESSAGE_BLINK_INTERVAL);

    connect(this, SIGNAL(focusItemChanged(QGraphicsItem *, QGraphicsItem *, Qt::FocusReason)), this, SLOT(focusChanged(QGraphicsItem *, QGraphicsItem *, Qt::FocusReason)));

    setBackgroundBrush(QColor(0, 0, 0));

    openMap("map.svg");
}


void Scene::showMessage(QString str, QColor col, float duration)
{
    mMessage->setDefaultTextColor(col);
    mMessageDuration = duration;
    mMessage->setPlainText(str);
}

void Scene::mousePressEvent(QGraphicsSceneMouseEvent *mouseEvent)
{
    QGraphicsScene::mousePressEvent(mouseEvent);
}

void Scene::mouseMoveEvent(QGraphicsSceneMouseEvent *mouseEvent)
{
    QGraphicsScene::mouseMoveEvent(mouseEvent);
}

void Scene::mouseReleaseEvent(QGraphicsSceneMouseEvent *mouseEvent)
{
    QGraphicsScene::mouseReleaseEvent(mouseEvent);
}

void Scene::keyPressEvent(QKeyEvent *keyEvent)
{
    QGraphicsScene::keyPressEvent(keyEvent);
}

void Scene::wheelEvent(QGraphicsSceneWheelEvent *event)
{
    // QGraphicsScene::wheelEvent(event);
    if( event->delta() > 0 )
        mZoom *= (1 + ZOOM_STEP);
    else
        mZoom *= (1 - ZOOM_STEP);

    update();

    event->accept();
}

void Scene::drawBackground(QPainter *painter, const QRectF &rect)
{
    QTransform t;
    t.scale(mZoom, mZoom);
    views().at(0)->setTransform(t);

    QGraphicsScene::drawBackground(painter, rect);

}

void Scene::showInfo(QString str)
{
    showMessage(str, MESSAGE_COLOR_INFO);
}

void Scene::showWarning(QString str)
{
    showMessage(str, MESSAGE_COLOR_WARNING);
}

void Scene::showError(QString str)
{
    showMessage(str, MESSAGE_COLOR_ERROR);
}

static QList<float> parseFunction(QString str, QString name)
{
    QList<float> result;

    int index = str.indexOf(name);
    if( index >=0 )
    {
        index += name.length() + 1;
        QString args = str.mid( index, str.indexOf(')') - index );
        QStringList argsList = args.split(',');
        int argsCount = argsList.length();
        for( int i = 0; i < argsCount; i ++)
            result.append(argsList[i].toFloat());
    }

    return result;
}

bool Scene::openMap(QString name)
{
    // open xml of the svg file
    Xml xml;
    xml.setPath(name);
    if( !xml.parse(QString("svg")) )
        return false;

    // read svg size
    mSvgSize.setHeight(xml.getRoot().getParamInt("height"));
    mSvgSize.setWidth(xml.getRoot().getParamInt("width"));


    QRegExp rePoint("\\s|[,]");

    XmlSectionList paths = xml.getRoot().getSections("path");

    // load svg transform
    QString tString = xml.getRoot().getSection("g").getParamString("transform");
    QList<float> floats = parseFunction(tString, "matrix");
    QTransform mainTransform(floats[0], floats[1], floats[2], floats[3], floats[4], floats[5]);

    int pathsCount = paths.lengh();

    // load all paths (parcels)
    for( int i = 0; i < pathsCount; i ++ )
    {
        XmlSection s = paths.getSection(i);

        QString id = s.getParamString("id");
        QString coords = s.getParamString("d");
        QString tParam = s.getParent().getParamString("transform");
        QString style = s.getParamString("style");

        // if style is missing, skip loading parcel
        if( style.isEmpty() )
            continue;

        // get fill color
        int index = style.indexOf("fill:");
        if( index < 0)
            continue;
        index += 5;
        QString colString = style.mid(index, 7);
        QColor col(colString);

        QTransform t;

        // get transform
        floats = parseFunction(tParam, "translate");
        if( floats.length() > 0 )
            t = t.translate(floats[0], floats[1]);

        QStringList fsl = coords.split(rePoint, QString::SkipEmptyParts );

        QPainterPath path;
        QPointF prevPt(0, 0);

        SvgPathMode pathMode = None;

        bool isRelative = false;
        int coordsCount = fsl.length();
        bool isFirstPt = false;
        for( int i = 0; i < coordsCount; i ++)
        {
            QChar firstCh = fsl[i][0];

            // read svg path mode
            switch(firstCh.toUpper().toLatin1())
            {
            case 'M': pathMode = MoveTo; isRelative = firstCh.isLower(); isFirstPt = true; continue;
            case 'L': pathMode = LineTo; isRelative = firstCh.isLower(); isFirstPt = true; continue;
            case 'H': pathMode = HLineTo; isRelative = firstCh.isLower(); isFirstPt = true; continue;
            case 'V': pathMode = VLineTo; isRelative = firstCh.isLower(); isFirstPt = true; continue;
            case 'C': pathMode = CurveTo; isRelative = firstCh.isLower(); isFirstPt = true; continue;
            case 'Z': pathMode = ClosePath; isRelative = firstCh.isLower(); isFirstPt = true; continue;
            }

            // exit loading path
            if( pathMode == ClosePath)
                break;


            //
            switch(pathMode)
            {
            case MoveTo:
                if( isRelative )
                    prevPt += QPointF(fsl[i].toFloat(), fsl[++i].toFloat());
                else
                    prevPt = QPointF(fsl[i].toFloat(), fsl[++i].toFloat());

                path.moveTo(prevPt);
                break;
            case LineTo:
                if( isRelative )
                    prevPt += QPointF(fsl[i].toFloat(), fsl[++i].toFloat());
                else
                    prevPt = QPointF(fsl[i].toFloat(), fsl[++i].toFloat());

                path.lineTo(prevPt);
                break;
            case HLineTo:

                if( isRelative )
                    prevPt += QPointF(fsl[i].toFloat(), prevPt.y());
                else
                    prevPt = QPointF(fsl[i].toFloat(), prevPt.y());

                path.lineTo(prevPt);
                break;
            case VLineTo:

                if( isRelative )
                    prevPt += QPointF(prevPt.x(), fsl[i].toFloat());
                else
                    prevPt = QPointF(prevPt.x(), fsl[i].toFloat());

                path.lineTo(prevPt);
                break;
            case CurveTo:
                {
                    QPointF p[3] = { QPointF(fsl[i].toFloat(), fsl[i+1].toFloat()), QPointF(fsl[i+2].toFloat(), fsl[i+3].toFloat()), QPointF(fsl[i+4].toFloat(), fsl[i+5].toFloat()) };

                    if( isRelative )
                    {
                        p[0] += prevPt;
                        p[1] += prevPt;
                        p[2] += prevPt;
                    }

                    prevPt = p[2];

                    path.cubicTo(p[0], p[1], p[2]);
                    i += 5;
                    break;
                }
            }
        }

        // create a new path item
        QGraphicsPathItem* pathItem = addPath(path, QPen(), col);


        // calculate end transformation
        QTransform endT = t * mainTransform;
        pathItem->setTransform(endT);

        // add text item
        QGraphicsTextItem* idTextItem = addText(id);

        // create new Parcel class
        Parcel* pParcel = new Parcel(pathItem, idTextItem);

        // and store it in pathItem data
        pathItem->setData(DATA_KEY_PARCEL, ptr2qv(pParcel) );
    }

    setSceneRect(QRectF(0, 0, mSvgSize.width(), mSvgSize.height()));

    return true;
}

void Scene::onSizeChanged(QRect rect)
{
    mSvg.setViewBox(rect);

    QSizeF ks = QSizeF( (float)rect.width() / (float)mSvgSize.width(), (float)rect.height() / (float)mSvgSize.height() );
    mZoom = ks.width() < ks.height() ? ks.width() : ks.height();
}


void Scene::onBlink()
{
    if( mMessageDuration < 0.0f)
        return;

    mMessageDuration -= MESSAGE_BLINK_INTERVAL;
    if( mMessageDuration < 0.0f)
    {
        mMessage->hide();
        mMessageBlink = false;
        return;
    }

    mMessageBlink = !mMessageBlink;

    if( mMessageBlink )
    {
        mMessage->show();
        int x = (sceneRect().width() - mMessage->textWidth()) / 2;
        int y = BORDER;
        mMessage->setPos(x, y);
    }
    else
        mMessage->hide();
}

void Scene::focusChanged(QGraphicsItem *newFocusItem, QGraphicsItem *oldFocusItem, Qt::FocusReason reason)
{
    if(newFocusItem)
        parcelFromPathItem(newFocusItem)->select(true);

    if(oldFocusItem)
        parcelFromPathItem(oldFocusItem)->select(false);

    update();
}

