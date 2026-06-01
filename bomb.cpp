#include "bomb.h"
#include "base_enemy.h"
#include "sound_manager.h"

#include <QPainter>
#include <QGraphicsScene>
#include <QGraphicsEllipseItem>
#include <QPixmap>
#include <QBrush>
#include <QPen>
#include <QColor>
#include <QLineF>
#include <QtMath>
#include <QDebug>
#include <QVector>
#include <QTransform>
#include <memory>


static QPixmap loadBombPixmap()
{
    static QPixmap cachedBomb;

    if (!cachedBomb.isNull()) {
        return cachedBomb;
    }

    QPixmap sheet(":/assets/towers-hd.png");

    if (sheet.isNull()) {
        qDebug() << "Failed to load towers-hd.png for bomb";

        QPixmap fallback(12, 12);
        fallback.fill(Qt::black);
        cachedBomb = fallback;
        return cachedBomb;
    }
    QPixmap trimmed = sheet.copy(1681, 1213, 16, 18);

    QPixmap result(28, 28);
    result.fill(Qt::transparent);

    QPainter painter(&result);
    painter.drawPixmap(6, 5, trimmed);
    painter.end();

    cachedBomb = result;
    return cachedBomb;
}

namespace
{

struct AtlasFrameInfo
{
    int x;
    int y;
    int w;
    int h;
    bool rotated;

    int sourceW;
    int sourceH;

    int drawX;
    int drawY;
    int drawW;
    int drawH;
};

static QPixmap buildFrameFromAtlas(const QPixmap &sheet, const AtlasFrameInfo &info)
{
    QPixmap part = sheet.copy(info.x, info.y, info.w, info.h);

    if (info.rotated) {
        QTransform transform;
        transform.rotate(-90);
        part = part.transformed(transform, Qt::FastTransformation);
    }

    QPixmap frame(info.sourceW, info.sourceH);
    frame.fill(Qt::transparent);

    QPainter painter(&frame);
    painter.drawPixmap(info.drawX, info.drawY, info.drawW, info.drawH, part);
    painter.end();

    return frame;
}

static const QVector<QPixmap> &loadExplosionFrames()
{
    static QVector<QPixmap> cachedFrames;

    if (!cachedFrames.isEmpty()) {
        return cachedFrames;
    }

    QPixmap sheet(":/assets/towers-hd.png");

    if (sheet.isNull()) {
        qDebug() << "Failed to load towers-hd.png for explosion animation";
        return cachedFrames;
    }


    static const AtlasFrameInfo infos[] = {
        {1390, 468,  46,  52, true,  100, 140, 22, 79, 52, 46}, // explosion_big_0001
        { 458, 672,  60,  66, false, 100, 140, 18, 65, 60, 66}, // explosion_big_0003
        { 693, 683, 108,  74, true,  100, 140,  9, 27, 74,108}, // explosion_big_0004
        { 146,   0, 124,  90, true,  100, 140,  4, 15, 90,124}, // explosion_big_0006
        {   0,1690, 128,  98, true,  100, 140,  0, 11, 98,128}, // explosion_big_0008
        {   0, 632, 136,  98, true,  100, 140,  1,  4, 98,136}, // explosion_big_0010
        {   0,1200, 130,  96, true,  100, 140,  1,  1, 96,130}, // explosion_big_0012
        {   0, 822, 132,  96, true,  100, 140,  2,  1, 96,132}, // explosion_big_0014
        { 582, 192,  94,  94, false, 100, 140,  2,  1, 94, 94}, // explosion_big_0016
        { 868,   0,  92,  90, false, 100, 140,  2,  2, 92, 90}, // explosion_big_0018
        { 146,1540,  86,  68, false, 100, 140,  8,  2, 86, 68}, // explosion_big_0019
        {1174, 410,  82,  56, false, 100, 140,  9,  2, 82, 56}  // explosion_big_0020
    };

    for (const AtlasFrameInfo &info : infos) {
        cachedFrames.push_back(buildFrameFromAtlas(sheet, info));
    }

    return cachedFrames;
}

static void playExplosionAnimation(QGraphicsScene *scene, const QPointF &centerPos)
{
    if (!scene) {
        return;
    }

    const QVector<QPixmap> &frames = loadExplosionFrames();

    if (frames.isEmpty()) {
        return;
    }

    QGraphicsPixmapItem *effect = new QGraphicsPixmapItem();
    effect->setPixmap(frames[0]);

    //这里用“底部对地面”的方式会比直接居中更自然一点
    effect->setOffset(-frames[0].width() / 2.0, -frames[0].height() + 20.0);
    effect->setPos(centerPos);
    effect->setZValue(99);

    scene->addItem(effect);

    QTimer *timer = new QTimer(scene);
    std::shared_ptr<int> frameIndex = std::make_shared<int>(0);

    QObject::connect(timer, &QTimer::timeout, scene, [effect, timer, frameIndex]() {
        const QVector<QPixmap> &frames = loadExplosionFrames();

        if (!effect || !effect->scene()) {
            timer->stop();
            timer->deleteLater();
            return;
        }

        ++(*frameIndex);

        if (*frameIndex >= frames.size()) {
            if (effect->scene()) {
                effect->scene()->removeItem(effect);
            }

            delete effect;
            timer->stop();
            timer->deleteLater();
            return;
        }

        effect->setPixmap(frames[*frameIndex]);
        effect->setOffset(-frames[*frameIndex].width() / 2.0,
                          -frames[*frameIndex].height() + 20.0);
    });

    timer->start(40);   //每帧40ms，大概25fps
}

} //namespace



Bomb::Bomb(QGraphicsItem *parent)
    : QObject(),
    QGraphicsPixmapItem(parent),
    m_damage(20),
    m_explosionRadius(50.0),
    m_targetPoint(0, 0),
    m_startPoint(0, 0),
    m_elapsedMs(0),
    m_flightDurationMs(650),//固定炮弹飞行时间
    m_arcHeight(80.0),
    m_moveTimer(new QTimer(this)),
    m_destroying(false)
{
    QPixmap pixmap = loadBombPixmap();

    setPixmap(pixmap);
    setOffset(-pixmap.width() / 2.0, -pixmap.height() / 2.0);
    setTransformOriginPoint(0, 0);
    setZValue(50);

    connect(m_moveTimer, &QTimer::timeout, this, &Bomb::moveToTarget);
}


Bomb::~Bomb()
{
    if (m_moveTimer) {
        m_moveTimer->stop();
        m_moveTimer->disconnect();
    }
}

void Bomb::setDamage(int damage)
{
    m_damage = damage;
}

void Bomb::setExplosionRadius(qreal radius)
{
    m_explosionRadius = radius;
}

void Bomb::setTargetPoint(const QPointF &targetPoint)
{
    m_targetPoint = targetPoint;
}

void Bomb::startMove()
{
    if (!m_moveTimer || m_moveTimer->isActive()) {
        return;
    }

    m_startPoint = scenePos();
    m_elapsedMs = 0;

    //固定飞行时间
    m_flightDurationMs = 650;

    //固定抛物线高度
    m_arcHeight = 80.0;

    m_moveTimer->start(16);
}


void Bomb::moveToTarget()
{
    if (m_destroying) {
        return;
    }

    if (!scene()) {
        destroySelf();
        return;
    }

    m_elapsedMs += m_moveTimer->interval();

    qreal t = static_cast<qreal>(m_elapsedMs) / m_flightDurationMs;

    if (t >= 1.0) {
        setPos(m_targetPoint);
        explode();
        return;
    }

    //起点到落点的线性插值
    qreal x = m_startPoint.x() + (m_targetPoint.x() - m_startPoint.x()) * t;
    qreal y = m_startPoint.y() + (m_targetPoint.y() - m_startPoint.y()) * t;

    //抛物线高度
    qreal parabolaOffset = 4.0 * m_arcHeight * t * (1.0 - t);
    y -= parabolaOffset;

    setPos(x, y);

    //根据抛物线切线方向旋转炮弹
    qreal dx = m_targetPoint.x() - m_startPoint.x();
    qreal dy = m_targetPoint.y() - m_startPoint.y()
               - 4.0 * m_arcHeight * (1.0 - 2.0 * t);

    qreal angle = qRadiansToDegrees(qAtan2(dy, dx));
    setRotation(angle + 90);
}


void Bomb::explode()
{
    if (!scene()) {
        destroySelf();
        return;
    }

    //炮弹真正爆炸时播放音效，和范围伤害时机保持一致
    SoundManager::playBomb();

    QGraphicsScene *currentScene = scene();
    QPointF explosionCenter = scenePos();

    QRectF searchRect(
        explosionCenter.x() - m_explosionRadius,
        explosionCenter.y() - m_explosionRadius,
        m_explosionRadius * 2,
        m_explosionRadius * 2
        );

    QList<QGraphicsItem *> items = currentScene->items(searchRect);

    for (QGraphicsItem *item : items) {
        BaseEnemy *enemy = dynamic_cast<BaseEnemy *>(item);

        if (!enemy || enemy->isDead()) {
            continue;
        }

        qreal distance = QLineF(explosionCenter, enemy->centerPos()).length();

        if (distance <= m_explosionRadius) {
            enemy->takeDamage(m_damage);
        }
    }

    //用图集里的爆炸帧动画
    playExplosionAnimation(currentScene, explosionCenter);

    destroySelf();
}


void Bomb::destroySelf()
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

    delete this;
}
