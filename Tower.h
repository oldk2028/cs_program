#ifndef TOWER_H
#define TOWER_H

#include <QPointF>
#include <QVector>
#include <QGraphicsRectItem>
#include <QColor>

#include "GameTypes.h"

class QGraphicsScene;

enum class TowerType{
    Archer, //弓箭塔
    Mage, //法师塔
    Cannon, //炮塔
    Barracks, //兵营
};

class Tower
{
public:
    Tower(QGraphicsScene *scene, const QPointF &pos , TowerType type);
    ~Tower();

    // 每一帧调用一次
    void update(QGraphicsScene *scene,
                const QVector<Enemy*> &enemies,
                QVector<Bullet*> &bullets);

    QPointF pos() const; // 返回塔的位置
    QGraphicsRectItem* graphicsItem() const; // 返回塔的图形

    TowerType type() const; //返回塔的类型

private:
    //根据类型初始化塔的属性
    void initByType();
    //寻找目标，攻击更接近终点的敌人
    Enemy* findTarget(const QVector<Enemy*> &enemies) const;
    //发射子弹
    void shoot(QGraphicsScene *scene,
               Enemy *target,
               QVector<Bullet*> &bullets);

private:
    QGraphicsRectItem *m_item = nullptr;

    QPointF m_pos;

    TowerType m_type;

    qreal m_range = 120.0;//射程
    int m_cooldownMax = 40;//冷却时间，攻速
    int m_cooldown = 0;//冷却计数
    int m_damage = 20;//伤害

    qreal m_projectileSpeed = 6.0;//子弹飞行速度

    QColor m_color = Qt::blue;//塔的颜色

    QColor m_projectileColor = Qt::yellow;//子弹颜色
};

#endif // TOWER_H
