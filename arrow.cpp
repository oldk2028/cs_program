#include "arrow.h"
#include "base_enemy.h"
#include "sound_manager.h"


#include <QPixmap>
#include <QGraphicsScene>
#include <QtMath>
#include <QTransform>
#include <QDebug>

//缓存箭
static QPixmap loadArrowPixmapFromAtlas()
{
    static QPixmap arrowPixmap;

    if (!arrowPixmap.isNull()) {
        return arrowPixmap;
    }

    static QPixmap sheet(":/assets/towers-hd.png");

    if (sheet.isNull()) {
        return QPixmap();
    }

    QPixmap frame = sheet.copy(138, 728, 6, 20);

    QTransform transform;
    transform.rotate(90);
    frame = frame.transformed(transform, Qt::SmoothTransformation);

    arrowPixmap = frame;
    return arrowPixmap;
}


Arrow::Arrow(QGraphicsItem *parent)
    : QObject(),
    QGraphicsPixmapItem(parent),
    m_damage(0),
    m_speed(8.0),
    m_target(nullptr),
    m_moveTimer(new QTimer(this)),
    m_destroying(false)
{
    QPixmap pixmap = loadArrowPixmapFromAtlas();

    if (pixmap.isNull()) {
        qDebug() << "Arrow pixmap is null";
    }

    setPixmap(pixmap);

    //让箭的坐标点位于图片中心
    setOffset(-pixmap.width() / 2.0, -pixmap.height() / 2.0);
    setTransformOriginPoint(0, 0);

    connect(m_moveTimer, &QTimer::timeout, this, &Arrow::moveToTarget);
}

Arrow::~Arrow()
{
    //箭被删除前先停掉计时器，避免 timeout 访问已经释放的箭对象
    if (m_moveTimer) {
        m_moveTimer->stop();
        m_moveTimer->disconnect();
    }
}

void Arrow::setDamage(int damage)
{
    m_damage = damage;
}

int Arrow::damage() const
{
    return m_damage;
}

void Arrow::setTarget(BaseEnemy *target)
{
    m_target = target;
}

void Arrow::startMove()
{
    if (m_moveTimer && !m_moveTimer->isActive()) {
        m_moveTimer->start(16);
    }
}

void Arrow::moveToTarget()
{
    if (m_destroying) {
        return;
    }

    //目标不存在、目标已死亡、或箭已经不在场景中时，销毁箭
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

            //播放命中音效
            SoundManager::playArrowHit();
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

    qreal angle = qRadiansToDegrees(qAtan2(dy, dx));

    setRotation(angle);
}

void Arrow::destroySelf()
{
    if (m_destroying) {
        return;
    }

    m_destroying = true;

    if (m_moveTimer) {
        m_moveTimer->stop();
        m_moveTimer->disconnect();
    }

    if (scene()) {
        scene()->removeItem(this);
    }

    deleteLater();
}
