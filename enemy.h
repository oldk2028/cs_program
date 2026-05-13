#ifndef ENEMY_H
#define ENEMY_H

#include <QPointF>
#include <QVector>
#include <QGraphicsRectItem>
#include <QColor>

#include "GameTypes.h"

class QGraphicsScene;

enum class EnemyType{
    Goblin,
    Orc,
    Wolf
};

class Enemy
{
public:
    Enemy(QGraphicsScene *scene,
          const QVector<QPointF> &waypoints,
          EnemyType type = EnemyType::Goblin);//场景，路径点，类型
    ~Enemy();
    //路径点移动
    void update(const QVector<QPointF> &waypoints);
    //受伤
    void takeDamage(int damage);
    //是否活着
    bool isAlive() const;
    //是否走到终点
    bool hasReachedEnd() const;
    //返回敌人位置
    QPointF pos() const;
    //返回目标路径点
    int targetIndex() const;
    //返回敌人图形
    QGraphicsEllipseItem* graphicsItem() const;
    //返回敌人类型
    EnemyType type() const;
    //返回金币
    int rewardGold() const;
private:
    //根据类型初始化
    void initByType();
    //标记死亡
    void markDead();
    //图形形象
     QGraphicsEllipseItem *m_item = nullptr;
    //敌人颜色（现在用颜色区分）
     QColor m_color = Qt::red;
     //目标点
     int m_targetIndex = 1;
     //速度
     qreal m_speed = 1.5;
     //当前血量
     int m_hp = 60;
     //最大血量
     int m_maxHp = 60;
     //金币奖励
     int m_rewardGold = 10;
     //是否存活
     bool m_alive = true;
     //是否到达终点
     bool m_reachedEnd = false;
     //类型
     EnemyType m_type = EnemyType::Goblin;
};

#endif // ENEMY_H
