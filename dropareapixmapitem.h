#ifndef DROPAREAPIXMAPITEM_H
#define DROPAREAPIXMAPITEM_H

#include <QGraphicsPixmapItem>
#include <QPixmap>
#include <QGraphicsProxyWidget>
#include <QObject>
#include <qlabel.h>
#include "base_tower.h"
#include "game_view.h"
class DropAreaPixmapItem : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT
public:
    // 构造时传入正常图片和悬停图片
    DropAreaPixmapItem(const QPixmap &normalPix, const QPixmap &hoverPix, QGraphicsScene* scene, QGraphicsItem *parent=nullptr);

protected:
    void hoverEnterEvent(QGraphicsSceneHoverEvent *event) override;
    void hoverLeaveEvent(QGraphicsSceneHoverEvent *event) override;
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;
private:
    QPixmap m_normalPix;   // 正常状态图片
    QPixmap m_hoverPix;    // 鼠标悬停时显示的图片
    int towerType;
    int towerLevel;
    BaseTower* tower;
    QFrame *m_currentMenuFrame = nullptr;
    QLabel *m_bgLabel = nullptr;
    QGraphicsPixmapItem *m_range = nullptr;
    QGraphicsScene* m_scene;
    void closeCustomMenu();
    QGraphicsProxyWidget *m_customMenuProxy = nullptr;
};

#endif // DROPAREAPIXMAPITEM_H