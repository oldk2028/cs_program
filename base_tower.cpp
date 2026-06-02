#include "base_tower.h"
#include "base_enemy.h"
#include "sound_manager.h"


#include <QGraphicsScene>
#include <QGraphicsTextItem>
#include <QBrush>
#include <QPainter>
#include <QPen>
#include <QLineF>
#include <QTransform>
#include <QDebug>
#include <QtMath>

namespace {
QPixmap buildFullRangeCircle(qreal radius)
{
    QPixmap guiSheet(":/assets/ingame_gui-hd.png");
    if (guiSheet.isNull()) {
        return QPixmap();
    }

    const QPixmap quarter = guiSheet.copy(287, 686, 160, 160);
    if (quarter.isNull()) {
        return QPixmap();
    }

    QPixmap full(quarter.width() * 2, quarter.height() * 2);
    full.fill(Qt::transparent);

    QPainter painter(&full);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    painter.drawPixmap(0, 0, quarter);
    painter.drawPixmap(quarter.width(), 0,
                       quarter.transformed(QTransform().scale(-1, 1), Qt::SmoothTransformation));
    painter.drawPixmap(0, quarter.height(),
                       quarter.transformed(QTransform().scale(1, -1), Qt::SmoothTransformation));
    painter.drawPixmap(quarter.width(), quarter.height(),
                       quarter.transformed(QTransform().scale(-1, -1), Qt::SmoothTransformation));
    painter.end();

    const int size = qRound(radius * 2.0);
    return full.scaled(size, size, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
}
}

BaseTower::BaseTower(QGraphicsItem *parent)
    : QObject(),
    QGraphicsPixmapItem(parent),
    m_towerType(ARCHER_1),
    m_level(1),
    m_force(0),
    m_scope(0),
    m_buildMoney(0),
    m_updateMoney(0),
    m_nextScope(0),
    m_shootIntervalMs(1000),
    m_shootTimer(new QTimer(this)),
    m_buildTimer(new QTimer(this)),
    m_smokeTimer(new QTimer(this)),
    m_buildBarBackground(nullptr),
    m_buildBar(nullptr),
    m_buildSmokeItem(nullptr),
    m_buildProgress(0),
    m_smokeFrameIndex(0),
    m_isBuilt(false),
    m_isUpdateMenuShown(false),
    m_scopeItem(nullptr),
    m_hasBasePosition(false),
    m_basePosition(0, 0)
{
    setAcceptedMouseButtons(Qt::LeftButton);
    //基类统一管理攻击计时器，子类只负责attackEnemy()
    connect(m_shootTimer, &QTimer::timeout, this, &BaseTower::shoot);

    //建造进度条计时器
    connect(m_buildTimer, &QTimer::timeout, this, &BaseTower::updateBuildAnimation);

    //建造完成烟雾动画计时器
    connect(m_smokeTimer, &QTimer::timeout, this, &BaseTower::updateBuildSmokeAnimation);
}

BaseTower::~BaseTower()
{
    stopTowerTimers();

    if (m_buildBarBackground) {
        if (m_buildBarBackground->scene()) {
            m_buildBarBackground->scene()->removeItem(m_buildBarBackground);
        }
        delete m_buildBarBackground;
        m_buildBarBackground = nullptr;
        m_buildBar = nullptr;
    }

    if (m_scopeItem) {
        if (m_scopeItem->scene()) {
            m_scopeItem->scene()->removeItem(m_scopeItem);
        }
        delete m_scopeItem;
        m_scopeItem = nullptr;
    }
}

void BaseTower::stopTowerTimers()
{
    if (m_shootTimer) {
        m_shootTimer->stop();
        m_shootTimer->disconnect();
    }

    if (m_buildTimer) {
        m_buildTimer->stop();
        m_buildTimer->disconnect();
    }

    if (m_smokeTimer) {
        m_smokeTimer->stop();
        m_smokeTimer->disconnect();
    }
}

QPixmap BaseTower::loadTowerFrame(int x, int y, int w, int h, bool rotated) const
{
    static QPixmap sheet(":/assets/towers-hd.png");

    if (sheet.isNull()) {
        qDebug() << "Failed to load towers-hd.png";
        return QPixmap();
    }

    QPixmap frame = sheet.copy(x, y, w, h);

    if (rotated) {
        QTransform transform;
        transform.rotate(-90);
        frame = frame.transformed(transform, Qt::SmoothTransformation);
    }

    return frame;
}


void BaseTower::setTowerStats(TowerType type,
                              int level,
                              int force,
                              qreal scope,
                              int buildMoney,
                              int updateMoney,
                              qreal nextScope,
                              int shootIntervalMs)
{
    m_towerType = type;
    m_level = level;
    m_force = force;
    m_scope = scope;
    m_buildMoney = buildMoney;
    m_updateMoney = updateMoney;
    m_nextScope = nextScope;
    m_shootIntervalMs = shootIntervalMs;
}

TowerType BaseTower::towerType() const
{
    return m_towerType;
}

int BaseTower::level() const
{
    return m_level;
}

int BaseTower::force() const
{
    return m_force;
}

qreal BaseTower::scope() const
{
    return m_scope;
}

int BaseTower::buildMoney() const
{
    return m_buildMoney;
}

int BaseTower::updateMoney() const
{
    return m_updateMoney;
}

qreal BaseTower::nextScope() const
{
    return m_nextScope;
}

bool BaseTower::isBuilt() const
{
    return m_isBuilt;
}

QPixmap BaseTower::buildPixmap() const
{
    return loadTowerFrame(1931, 845, 42, 72, true);
}

void BaseTower::buildTower()
{
    startBuildAnimation();
}

void BaseTower::upgradeTower()
{
    updateTower();
}

void BaseTower::demolishTower()
{
    stopTowerTimers();

    if (m_scopeItem) {
        if (m_scopeItem->scene()) {
            m_scopeItem->scene()->removeItem(m_scopeItem);
        }
        delete m_scopeItem;
        m_scopeItem = nullptr;
    }

    if (scene()) {
        scene()->removeItem(this);
    }

    deleteLater();
}

void BaseTower::setBasePosition(const QPointF &scenePos)
{
    m_basePosition = scenePos;
    m_hasBasePosition = true;
    alignToBasePosition();
}

QPointF BaseTower::basePosition() const
{
    return m_hasBasePosition ? m_basePosition : sceneBoundingRect().center();
}

void BaseTower::alignToBasePosition()
{
    if (!m_hasBasePosition) {
        return;
    }

    setPos(m_basePosition.x() - boundingRect().center().x(),
           m_basePosition.y() - boundingRect().center().y());
}

void BaseTower::setPaused(bool paused)
{
    const QList<QTimer *> timers = {m_shootTimer, m_buildTimer, m_smokeTimer};
    for (QTimer *timer : timers) {
        if (!timer) {
            continue;
        }
        if (paused) {
            timer->stop();
        }
    }

    if (!paused) {
        if (m_buildProgress < 100 && m_buildTimer) {
            m_buildTimer->start(16);
        } else {
            if (m_smokeFrameIndex > 0 && m_buildSmokeItem && m_smokeTimer) {
                m_smokeTimer->start(70);
            }
            if (m_isBuilt && m_shootTimer && !m_shootTimer->isActive()) {
                m_shootTimer->start(m_shootIntervalMs);
            }
        }
    }
}

void BaseTower::setSelectedForGame(bool selected)
{
    if (selected) {
        const QPixmap rangePixmap = buildFullRangeCircle(m_scope);

        if (!m_scopeItem) {
            m_scopeItem = new QGraphicsPixmapItem();
            m_scopeItem->setZValue(5);
            if (scene()) {
                scene()->addItem(m_scopeItem);
            }
        } else if (!m_scopeItem->scene() && scene()) {
            scene()->addItem(m_scopeItem);
        }

        if (!rangePixmap.isNull()) {
            m_scopeItem->setPixmap(rangePixmap);
            m_scopeItem->setOffset(0, 0);
        }

        if (!rangePixmap.isNull()) {
            const QPointF center = basePosition();
            m_scopeItem->setPos(center.x() - rangePixmap.width() / 2.0,
                                center.y() - rangePixmap.height() / 2.0);
            m_scopeItem->show();
        }
    } else if (m_scopeItem) {
        if (m_scopeItem->scene()) {
            m_scopeItem->scene()->removeItem(m_scopeItem);
        }
        delete m_scopeItem;
        m_scopeItem = nullptr;
    }
}

void BaseTower::startBuildAnimation()
{
    m_isBuilt = false;
    m_buildProgress = 0;

    if (m_buildBarBackground) {
        if (m_buildBarBackground->scene()) {
            m_buildBarBackground->scene()->removeItem(m_buildBarBackground);
        }
        delete m_buildBarBackground;
        m_buildBarBackground = nullptr;
        m_buildBar = nullptr;
    }

    // 播放建造开始音效
    SoundManager::playTowerBuilding();

    //记录正式塔图片。建造结束后会切回这张图。
    m_finalTowerPixmap = pixmap();

    QPixmap constructingPixmap = buildPixmap();

    if (!constructingPixmap.isNull()) {
        setPixmap(constructingPixmap);
        setTransformOriginPoint(boundingRect().center());
        alignToBasePosition();
        moveBy(0, 12);
    }

    QPixmap buildBarBgPixmap = loadTowerFrame(1322, 468, 12, 58, true);

    m_buildBarFullPixmap = loadTowerFrame(564, 354, 8, 54, true);

    if (buildBarBgPixmap.isNull() || m_buildBarFullPixmap.isNull()) {
        qDebug() << "Build bar resource missing";
        m_buildTimer->start(50);
        return;
    }

    //建造条显示在建造中塔图的上方
    qreal barX = boundingRect().center().x() - buildBarBgPixmap.width() / 2.0;
    qreal barY = -14;

    m_buildBarBackground = new QGraphicsPixmapItem(buildBarBgPixmap, this);
    m_buildBarBackground->setPos(barX, barY);
    m_buildBarBackground->setZValue(20);

    //进度条作为背景条的子图元，坐标相对于背景条
    m_buildBar = new QGraphicsPixmapItem(m_buildBarBackground);
    m_buildBar->setPos(2, 2);
    m_buildBar->setZValue(21);

    //提前把建造完成后的烟雾帧裁好。
    if (m_buildSmokeFrames.isEmpty()) {
        m_buildSmokeFrames << loadTowerFrame(925, 1005, 70, 30, false);
        m_buildSmokeFrames << loadTowerFrame(799, 1720, 76, 34, false);
        m_buildSmokeFrames << loadTowerFrame(799, 1065, 80, 36, false);
        m_buildSmokeFrames << loadTowerFrame(799, 949, 80, 36, false);
        m_buildSmokeFrames << loadTowerFrame(1465, 845, 36, 82, true);
        m_buildSmokeFrames << loadTowerFrame(1229, 845, 36, 82, true);
        m_buildSmokeFrames << loadTowerFrame(1429, 845, 34, 82, true);
    }

    //用 16ms 刷新建造条
    m_buildTimer->start(16);

}

void BaseTower::updateBuildAnimation()
{
    m_buildProgress += 3;

    if (m_buildBar && !m_buildBarFullPixmap.isNull()) {
        int fullWidth = m_buildBarFullPixmap.width();
        int fullHeight = m_buildBarFullPixmap.height();

        int currentWidth = qRound(fullWidth * m_buildProgress / 100.0);
        currentWidth = qBound(0, currentWidth, fullWidth);

        QPixmap currentBar = m_buildBarFullPixmap.copy(0, 0, currentWidth, fullHeight);
        m_buildBar->setPixmap(currentBar);
    }

    if (m_buildProgress < 100) {
        return;
    }

    m_buildTimer->stop();
    finishBuildAnimation();
}

void BaseTower::finishBuildAnimation()
{
    //建造完成后彻底移除建造条，避免升级动画结束后残留在场景里。
    if (m_buildBarBackground) {
        if (m_buildBarBackground->scene()) {
            m_buildBarBackground->scene()->removeItem(m_buildBarBackground);
        }
        delete m_buildBarBackground;
        m_buildBarBackground = nullptr;
        m_buildBar = nullptr;
    }

    //切回正式塔图片
    if (!m_finalTowerPixmap.isNull()) {
        setPixmap(m_finalTowerPixmap);
        setTransformOriginPoint(boundingRect().center());
        alignToBasePosition();
    }
    //先播放烟雾，再进入可攻击状态
    playBuildSmokeAnimation();

    //建造完成，可以创建自己的显示部件
    onBuildFinished();

    m_isBuilt = true;

    if (m_shootTimer && !m_shootTimer->isActive()) {
        m_shootTimer->start(m_shootIntervalMs);
    }
}

void BaseTower::playBuildSmokeAnimation()
{

    if (m_buildSmokeFrames.isEmpty() || m_buildSmokeFrames.first().isNull()) {
        qDebug() << "Build smoke frames missing";
        return;
    }

    m_smokeFrameIndex = 0;

    m_buildSmokeItem = new QGraphicsPixmapItem(this);
    m_buildSmokeItem->setPixmap(m_buildSmokeFrames.first());
    m_buildSmokeItem->setZValue(99);

    centerBuildSmokeItem();

    //烟雾动画帧率，数值越小播放越快
    m_smokeTimer->start(70);
}

void BaseTower::updateBuildSmokeAnimation()
{
    if (!m_buildSmokeItem || m_buildSmokeFrames.isEmpty()) {
        m_smokeTimer->stop();
        return;
    }

    m_smokeFrameIndex++;

    if (m_smokeFrameIndex >= m_buildSmokeFrames.size()) {
        m_smokeTimer->stop();

        //烟雾播完后隐藏即可，不手动 delete
        m_buildSmokeItem->hide();
        m_buildSmokeItem = nullptr;
        return;
    }

    m_buildSmokeItem->setPixmap(m_buildSmokeFrames[m_smokeFrameIndex]);
    centerBuildSmokeItem();
}

void BaseTower::centerBuildSmokeItem()
{
    if (!m_buildSmokeItem) {
        return;
    }

    QPixmap smokePixmap = m_buildSmokeItem->pixmap();

    qreal x = boundingRect().center().x() - smokePixmap.width() / 2.0;
    qreal y = boundingRect().center().y() - smokePixmap.height() / 2.0;

    m_buildSmokeItem->setPos(x, y);
}

BaseEnemy *BaseTower::findNearestEnemy() const
{
    if (!scene()) {
        return nullptr;
    }

    BaseEnemy *targetEnemy = nullptr;
    qreal nearestDistance = m_scope;

    QPointF towerCenter = basePosition();

    QList<QGraphicsItem *> allItems = scene()->items();

    for (QGraphicsItem *item : allItems) {
        BaseEnemy *enemy = dynamic_cast<BaseEnemy *>(item);

        if (!enemy || enemy->isDead()) {
            continue;
        }

        qreal distance = QLineF(towerCenter, enemy->centerPos()).length();

        //只锁定攻击范围内最近的敌人
        if (distance <= m_scope && distance < nearestDistance) {
            nearestDistance = distance;
            targetEnemy = enemy;
        }
    }

    return targetEnemy;
}

void BaseTower::shoot()
{
    if (!m_isBuilt || !scene()) {
        return;
    }

    BaseEnemy *targetEnemy = findNearestEnemy();

    if (!targetEnemy) {
        return;
    }

    //具体攻击方式交给子类
    attackEnemy(targetEnemy);
}

void BaseTower::updateTower()
{
    qDebug() << "BaseTower updateTower called";
}

void BaseTower::showUpdateMenu()
{
    // 升级/删除按钮由 GameView 用正式 HUD 素材显示。
}
void BaseTower::onBuildFinished()
{
    //默认什么都不做。

}

void BaseTower::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    emit clicked(this);
    event->accept();
}
