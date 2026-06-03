#include "pointselector.h"
#include "base_tower.h"
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsView>

void centerPixmapItemAt(QGraphicsPixmapItem *item, const QPointF &centerPos)
{
    if (!item) return;
    QPixmap pix = item->pixmap();
    if (pix.isNull()) return;

    qreal scale = item->scale();               // 获取当前缩放比例
    qreal scaledWidth = pix.width() * scale;   // 实际显示宽度
    qreal scaledHeight = pix.height() * scale; // 实际显示高度
    qDebug()<<"scale"<<scale<<" width"<<scaledWidth<<" height"<<scaledHeight;
    // 计算左上角位置：中心点坐标减去半宽/半高
    QPointF res = QPointF(centerPos.x() - scaledWidth / 2.0,
                          centerPos.y() - scaledHeight / 2.0);
    qDebug()<<"res->pos()"<<res;
    item->setPos(res);
}

PointSelector::PointSelector(const QPixmap &rangePix, QPointF &tower,
                             QGraphicsScene *scene, QObject *parent)
    : QObject(parent), QGraphicsPixmapItem(rangePix), m_tower(tower)
{
    // 范围缩放
    this->setScale(130.0/200);

    m_image = rangePix.toImage();
    setAcceptHoverEvents(true);
    setAcceptedMouseButtons(Qt::LeftButton);

    if (scene){
        scene->addItem(this);
        // 创建背景矩形项，用于保持十字光标
        m_backgroundItem = new QGraphicsRectItem(scene->sceneRect());
        m_backgroundItem->setPen(Qt::NoPen);
        m_backgroundItem->setBrush(Qt::NoBrush);
        m_backgroundItem->setAcceptedMouseButtons(Qt::NoButton);
        m_backgroundItem->setZValue(-1000);
        scene->addItem(m_backgroundItem);

        // 安装事件过滤器到场景，用于捕获图片外部的点击
        scene->installEventFilter(this);
    }
    centerPixmapItemAt(this,m_tower);

    // 加载自定义光标图片
    QPixmap handPix(":/images/target.png");
    QPixmap crossPix(":/images/targetoutofrange.png");
    m_handCursor = QCursor(handPix, handPix.width()/2, handPix.height()/2);
    m_crossCursor = QCursor(crossPix, crossPix.width()/2, crossPix.height()/2);

    setCursor(m_handCursor);
    if (m_backgroundItem)
        m_backgroundItem->setCursor(m_crossCursor);
}

PointSelector::~PointSelector()
{
    if (scene()) {
        scene()->removeEventFilter(this);
        if (m_backgroundItem) {
            scene()->removeItem(m_backgroundItem);
            delete m_backgroundItem;
        }
        scene()->removeItem(this);
    }
}

bool PointSelector::isOpaqueAtPos(const QPointF &itemPos) const
{
    if (!boundingRect().contains(itemPos))
        return false;
    int x = static_cast<int>(itemPos.x());
    int y = static_cast<int>(itemPos.y());
    if (x < 0 || x >= m_image.width() || y < 0 || y >= m_image.height())
        return false;
    QRgb pixel = m_image.pixel(x, y);
    return qAlpha(pixel) > 0;
}

void PointSelector::cancelSelection()
{
    emit cancelled();
    deleteLater();
}

void PointSelector::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        QPointF itemPos = event->pos();
        if (isOpaqueAtPos(itemPos)) {
            emit pointSelected(event->scenePos());
            deleteLater();
            return;
        } else {
            // 点击在图片透明区域，取消选点
            cancelSelection();
            return;
        }
    }
    QGraphicsPixmapItem::mousePressEvent(event);
}

void PointSelector::hoverMoveEvent(QGraphicsSceneHoverEvent *event)
{
    QPointF itemPos = event->pos();
    bool opaque = isOpaqueAtPos(itemPos);
    setCursor(opaque ? m_handCursor : m_crossCursor);
    QGraphicsPixmapItem::hoverMoveEvent(event);
}

void PointSelector::hoverLeaveEvent(QGraphicsSceneHoverEvent *event)
{
    // 鼠标离开图片，光标由背景矩形负责，无需操作
    QGraphicsPixmapItem::hoverLeaveEvent(event);
}

bool PointSelector::eventFilter(QObject *watched, QEvent *event)
{
    if (event->type() == QEvent::GraphicsSceneMousePress) {
        QGraphicsSceneMouseEvent *mouseEvent = static_cast<QGraphicsSceneMouseEvent*>(event);
        if (mouseEvent->button() == Qt::LeftButton) {
            QGraphicsItem *clickedItem = scene()->itemAt(mouseEvent->scenePos(), QTransform());
            // 如果点击的不是当前 PointSelector 本身，则取消选点
            if (clickedItem != this) {
                cancelSelection();
                return false; // 继续传递事件
            }
        }
    }
    return QObject::eventFilter(watched, event);
}