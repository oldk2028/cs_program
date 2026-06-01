#include "magic_bolt.h"
#include "base_enemy.h"

#include <QGraphicsScene>
#include <QTransform>
#include <QDebug>
#include <QtMath>

//裁剪魔法弹单帧
static QPixmap cachedBoltFrame(int x, int y, int w, int h, bool rotated)
{
    static QPixmap sheet(":/assets/towers-hd.png");

    if (sheet.isNull()) {
        return QPixmap();
    }

    QPixmap frame = sheet.copy(x, y, w, h);

    if (rotated) {
        QTransform transform;
        transform.rotate(90);
        frame = frame.transformed(transform, Qt::SmoothTransformation);
    }

    return frame;
}

//缓存所有魔法弹动画帧
static QVector<QPixmap> cachedBoltFrames()
{
    static QVector<QPixmap> frames = {
        cachedBoltFrame(128, 1790, 16, 24, true),
        cachedBoltFrame(2031, 1051, 16, 30, true),
        cachedBoltFrame(2001, 1593, 26, 30, false),
        cachedBoltFrame(1553, 1631, 24, 28, false),
        cachedBoltFrame(1329, 1805, 28, 26, true),
        cachedBoltFrame(979, 1979, 16, 16, false)
    };

    return frames;
}


MagicBolt::MagicBolt(QGraphicsItem *parent)
    : QObject(),
    QGraphicsPixmapItem(parent),
    m_damage(0),
    m_speed(12.0),
    m_target(nullptr),
    m_moveTimer(new QTimer(this)),
    m_animTimer(new QTimer(this)),
    m_frameIndex(0),
    m_destroying(false)
{
    m_frames = cachedBoltFrames();

    if (!m_frames.isEmpty() && !m_frames.first().isNull()) {
        setPixmap(m_frames.first());
        setOffset(-pixmap().width() / 2.0, -pixmap().height() / 2.0);
    } else {
        qDebug() << "MagicBolt frame is null";
    }

    setTransformOriginPoint(0, 0);

    connect(m_moveTimer, &QTimer::timeout, this, &MagicBolt::moveToTarget);
    connect(m_animTimer, &QTimer::timeout, this, &MagicBolt::updateAnimation);
}

MagicBolt::~MagicBolt()
{
    //魔法弹销毁前停掉计时器
    if (m_moveTimer) {
        m_moveTimer->stop();
        m_moveTimer->disconnect();
    }

    if (m_animTimer) {
        m_animTimer->stop();
        m_animTimer->disconnect();
    }
}

QPixmap MagicBolt::loadBoltFrame(int x, int y, int w, int h, bool rotated) const
{
    static QPixmap sheet(":/assets/towers-hd.png");

    if (sheet.isNull()) {
        qDebug() << "Failed to load towers-hd.png for MagicBolt";
        return QPixmap();
    }

    QPixmap frame = sheet.copy(x, y, w, h);

    if (rotated) {
        QTransform transform;
        transform.rotate(90);
        frame = frame.transformed(transform, Qt::SmoothTransformation);
    }

    return frame;
}

void MagicBolt::setDamage(int damage)
{
    m_damage = damage;
}

void MagicBolt::setTarget(BaseEnemy *target)
{
    m_target = target;
}

void MagicBolt::startMove()
{
    if (m_moveTimer && !m_moveTimer->isActive()) {
        m_moveTimer->start(16);
    }

    if (m_animTimer && !m_animTimer->isActive()) {
        m_animTimer->start(70);
    }
}

void MagicBolt::moveToTarget()
{
    if (m_destroying) {
        return;
    }

    //目标不存在、死亡、或魔法弹不在场景中时，直接销毁
    if (!scene() || m_target.isNull() || m_target->isDead()) {
        destroySelf();
        return;
    }

    QPointF targetPos = m_target->centerPos();
    QPointF currentPos = scenePos();

    qreal dx = targetPos.x() - currentPos.x();
    qreal dy = targetPos.y() - currentPos.y();
    qreal distance = qSqrt(dx * dx + dy * dy);

    //命中敌人
    if (distance < 10) {
        if (!m_target.isNull() && !m_target->isDead()) {
            m_target->takeDamage(m_damage);
        }

        destroySelf();
        return;
    }

    if (distance <= 0.001) {
        return;
    }

    qreal vx = dx / distance;
    qreal vy = dy / distance;

    setPos(x() + vx * m_speed, y() + vy * m_speed);

    //让魔法弹朝飞行方向旋转
    qreal angle = qRadiansToDegrees(qAtan2(dy, dx));
    setRotation(angle);
}

void MagicBolt::updateAnimation()
{
    if (m_destroying || m_frames.isEmpty()) {
        return;
    }

    m_frameIndex++;
    m_frameIndex %= m_frames.size();

    QPixmap frame = m_frames[m_frameIndex];

    if (frame.isNull()) {
        return;
    }

    setPixmap(frame);
    setOffset(-frame.width() / 2.0, -frame.height() / 2.0);
}

void MagicBolt::destroySelf()
{
    if (m_destroying) {
        return;
    }

    m_destroying = true;

    if (m_moveTimer) {
        m_moveTimer->stop();
        m_moveTimer->disconnect();
    }

    if (m_animTimer) {
        m_animTimer->stop();
        m_animTimer->disconnect();
    }

    if (scene()) {
        scene()->removeItem(this);
    }

    deleteLater();
}
