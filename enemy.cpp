#include "enemy.h"

#include <QGraphicsScene>
#include <QPen>
#include <QBrush>
#include <QtMath>

Enemy::Enemy(QGraphicsScene *scene,
             const QVector<QPointF> &waypoints,
             EnemyType type)
    : m_type(type)
{
    initByType();
    //保护性措施
    if (!scene) return;
    if (waypoints.isEmpty()) return ;
    //创建图形
    m_item = scene->addEllipse(-15, -15, 30, 30,
                               QPen(Qt::black),
                               QBrush(m_color));
    //出生在第一个点
    m_item->setPos(waypoints[0]);
    //显示在路径之上，子弹之下
    m_item->setZValue(1);
    //第一个目标点
    m_targetIndex = 1;
}
    //析构
Enemy::~Enemy()
{
    delete m_item;
    m_item = nullptr;
}
//根据类型设置属性
void Enemy::initByType()
{
    switch (m_type) {
    case EnemyType::Goblin:
        //哥布林，基础怪
        m_speed = 2.0;
        m_maxHp = 45;
        m_hp = m_maxHp;
        m_rewardGold = 8;
        m_color = QColor(220, 60, 60);
        break;

    case EnemyType::Orc:
        //兽人，血厚一点的
        m_speed = 2.0;
        m_maxHp = 120;
        m_hp = m_maxHp;
        m_rewardGold = 12;
        m_color = QColor(160, 70, 40);
        break;

    case EnemyType::Wolf:
        //狼，速度快，血少
        m_speed = 3.5;
        m_maxHp = 30;
        m_hp = m_maxHp;
        m_rewardGold = 5;
        m_color = QColor(90, 90, 90);
        break;
    }
}
void Enemy::update(const QVector<QPointF> &waypoints)
{
    // 死亡敌人不再移动。
    if (!m_alive) {
        return;
    }

    // 没有图形对象，无法移动。
    if (!m_item) {
        return;
    }

    // 如果目标点下标已经超过路径数组，说明敌人已经到达终点
    if (m_targetIndex >= waypoints.size()) {
        m_reachedEnd = true;
        markDead();
        return;
    }

    //当前敌人位置
    QPointF cur = m_item->pos();

    //当前要走向的目标路径点
    QPointF tgt = waypoints[m_targetIndex];

    //从当前位置指向目标点的向量
    QPointF diff = tgt - cur;

    //计算距离
    qreal dist = qSqrt(diff.x() * diff.x() + diff.y() * diff.y());

    //防止出现除零问题
    if (dist < 0.0001) {
        m_item->setPos(tgt);
        ++m_targetIndex;
        return;
    }

    //如果这一帧可以直接到达目标点，就把敌人放到目标点，并切换到下一个路径点
    if (dist <= m_speed) {
        m_item->setPos(tgt);
        ++m_targetIndex;
    }
    else {
        // 否则沿着目标方向移动 m_speed 距离
        // diff / dist 是单位方向向量
        // 再乘以 m_speed，就是本帧移动量
        m_item->setPos(cur + diff / dist * m_speed);
    }
}
void Enemy::takeDamage(int damage)
{
    //死亡敌人不再受伤
    if (!m_alive) {
        return;
    }

    //扣血
    m_hp -= damage;

    //血量小于等于 0，死亡
    if (m_hp <= 0) {
        m_hp = 0;
        markDead();
    }
}
//死亡
void Enemy::markDead()
{
    m_alive = false;
}
//检查是否活着
bool Enemy::isAlive() const
{
    return m_alive;
}
//检查是否达到终点
bool Enemy::hasReachedEnd() const
{
    return m_reachedEnd;
}
//返回坐标
QPointF Enemy::pos() const
{
    if (!m_item) {
        return QPointF();
    }

    return m_item->pos();
}
//返回目标点
int Enemy::targetIndex() const
{
    return m_targetIndex;
}
//返回图形
QGraphicsEllipseItem* Enemy::graphicsItem() const
{
    return m_item;
}
//返回类型
EnemyType Enemy::type() const
{
    return m_type;
}
//返回金币
int Enemy::rewardGold() const
{
    return m_rewardGold;
}