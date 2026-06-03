#ifndef POINTSELECTOR_H
#define POINTSELECTOR_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QPixmap>
#include <QCursor>

void centerPixmapItemAt(QGraphicsPixmapItem *item, const QPointF &centerPos);

class BaseTower;

class PointSelector : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT
public:
    explicit PointSelector(const QPixmap &rangePix, QPointF &tower,
                           QGraphicsScene *scene, QObject *parent = nullptr);
    ~PointSelector();

signals:
    void pointSelected(QPointF scenePos);   // 有效选点
    void cancelled();                       // 用户取消选点（点击无效区域）

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void hoverMoveEvent(QGraphicsSceneHoverEvent *event) override;
    void hoverLeaveEvent(QGraphicsSceneHoverEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    bool isOpaqueAtPos(const QPointF &itemPos) const;
    void cancelSelection();                 // 取消选点并销毁

    QImage m_image;
    QPointF &m_tower;
    QCursor m_handCursor;
    QCursor m_crossCursor;
    QGraphicsRectItem *m_backgroundItem;
};

#endif // POINTSELECTOR_H