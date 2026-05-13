#include "tower.h"
#include "enemy.h"

#include <QGraphicsScene>
#include <QPen>
#include <QBrush>
#include <QtMath>

Tower::Tower(QGraphicsScene *scene, const QPointF &pos, TowerType type)
    : m_pos(pos),
    m_type(type)
{
    initByType();//根据类型设置属性

    if (!scene) return;//避免崩溃

    m_item = scene->addRect(-15, -15, 30, 30,
                            QPen(Qt::black),
                            QBrush(m_color));//先用矩形代替防御塔

    m_item->setPos(m_pos);//位置
    m_item->setZValue(2);//z值
}

Tower::~Tower()
{
    delete m_item;
    m_item = nullptr;
}

void Tower::initByType()
{
    switch (m_type) {
    case TowerType::Archer:
        // 弓箭塔：攻击频率快，单发伤害较低，子弹速度快
        m_range = 130.0;
        m_cooldownMax = 25;
        m_damage = 12;
        m_projectileSpeed = 8.0;

        // 颜色：蓝色塔，黄色子弹。
        m_color = QColor(40, 120, 255);
        m_projectileColor = QColor(255, 230, 80);
        break;

    case TowerType::Mage:
        // 法师塔：攻击频率慢，单发伤害高，子弹速度稍慢
        m_range = 120.0;
        m_cooldownMax = 55;
        m_damage = 35;
        m_projectileSpeed = 5.0;

        // 颜色：紫色塔，紫色子弹。
        m_color = QColor(150, 80, 220);
        m_projectileColor = QColor(180, 120, 255);
        break;

    case TowerType::Cannon:
        // 炮塔：攻击频率更慢，伤害中等
        m_range = 110.0;
        m_cooldownMax = 70;
        m_damage = 28;
        m_projectileSpeed = 4.5;

        // 颜色：棕色塔，灰色炮弹。
        m_color = QColor(120, 80, 40);
        m_projectileColor = QColor(80, 80, 80);
        break;

    case TowerType::Barracks:
        // 兵营：生成士兵阻挡敌人
        // 涉及到寻路逻辑等等，先占位，不让它攻击
        m_range = 100.0;
        m_cooldownMax = 999999;
        m_damage = 0;
        m_projectileSpeed = 0;

        // 颜色：绿色塔。
        m_color = QColor(80, 180, 80);
        m_projectileColor = Qt::transparent;
        break;
    }
}
void Tower::update(QGraphicsScene *scene,
                   const QVector<Enemy*> &enemies,
                   QVector<Bullet*> &bullets)
{   //先不管兵营
    if (m_type == TowerType::Barracks) {
        return;
    }
    //冷却时间未结束，禁止攻击
    if (m_cooldown > 0) {
        --m_cooldown;
        return;
    }
    //找敌人
    Enemy *target = findTarget(enemies);
    //开火，冷却
    if (target) {
        shoot(scene, target, bullets);
        m_cooldown = m_cooldownMax;
    }
}
//返回塔的位置
QPointF Tower::pos() const
{
    return m_pos;
}
//返回塔的图形
QGraphicsRectItem* Tower::graphicsItem() const
{
    return m_item;
}
//返回塔的类型
TowerType Tower::type() const
{
    return m_type;
}
//找敌人
Enemy* Tower::findTarget(const QVector<Enemy*> &enemies) const
{
    Enemy *bestTarget = nullptr;
    int bestIndex = -1;

    for (Enemy *e : enemies) {
        //跳过非法敌人(后续涉及打不了的敌人)
        if (!e || !e->isAlive()) {
            continue;
        }
        //计算距离
        QPointF diff = e->pos() - m_pos;

        qreal distSq = diff.x() * diff.x() + diff.y() * diff.y();
        qreal rangeSq = m_range * m_range;

        //射程之外，不打
        if (distSq > rangeSq) {
            continue;
        }
        // targetIndex 越大，说明越接近终点
        if (e->targetIndex() > bestIndex) {
            bestTarget = e;
            bestIndex = e->targetIndex();
        }
    }

    return bestTarget;
}

void Tower::shoot(QGraphicsScene *scene,
                  Enemy *target,
                  QVector<Bullet*> &bullets)
{
    //防御
    if (!scene || !target || !target->isAlive()) return;

    Bullet *b = new Bullet;

    //先用小圆点代替子弹
    b->item = scene->addEllipse(-4, -4, 8, 8,
                                QPen(Qt::black),
                                QBrush(m_projectileColor));

    //发射
    b->item->setPos(m_pos);
    //显示在塔和敌人上方
    b->item->setZValue(3);
    b->target = target;
    // 不同塔可以有不同的子弹速度。
    b->speed = m_projectileSpeed;
    // 设置子弹伤害。
    b->damage = m_damage;
    b->alive = true;

    bullets.append(b);
}
