#include "base_tower.h"
#include "base_enemy.h"
#include "sound_manager.h"


#include <QGraphicsScene>
#include <QGraphicsTextItem>
#include <QBrush>
#include <QPen>
#include <QLineF>
#include <QTransform>
#include <QDebug>
#include <QtMath>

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
    m_isUpdateMenuShown(false)
{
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
}

//停止塔自身所有计时器，避免拆除或销毁timeout继续访问对象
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

//返回塔是否已经建造完成
bool BaseTower::isBuilt() const
{
    return m_isBuilt;
}

QPixmap BaseTower::buildPixmap() const
{
    return loadTowerFrame(1931, 845, 42, 72, true);
}


void BaseTower::startBuildAnimation()
{
    m_isBuilt = false;
    m_buildProgress = 0;

    // 播放建造开始音效
    SoundManager::playTowerBuilding();

    //记录正式塔图片。建造结束后会切回这张图。
    m_finalTowerPixmap = pixmap();

    QPixmap constructingPixmap = buildPixmap();

    if (!constructingPixmap.isNull()) {
        setPixmap(constructingPixmap);
        setTransformOriginPoint(boundingRect().center());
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
    //建造完成后隐藏建造条，不手动 delete，避免图元父子释放冲突
    if (m_buildBarBackground) {
        m_buildBarBackground->hide();
    }

    //切换正式塔图片前，记录建造中图片的底部中心点
    //这样正式塔出现时，可以和建造动画的“落地点”对齐
    QPointF oldBottomCenter = mapToScene(QPointF(
        boundingRect().center().x(),
        boundingRect().bottom()
        ));

    //切回正式塔图片
    if (!m_finalTowerPixmap.isNull()) {
        setPixmap(m_finalTowerPixmap);
        setTransformOriginPoint(boundingRect().center());

        //切换图片后，正式塔尺寸变大，默认会向右下偏移
        //这里把正式塔的底部中心拉回原来的位置
        QPointF newBottomCenter = mapToScene(QPointF(
            boundingRect().center().x(),
            boundingRect().bottom()
            ));

        QPointF offset = oldBottomCenter - newBottomCenter;
        moveBy(offset.x(), offset.y());
    }
    //先播放烟雾，再进入可攻击状态
    playBuildSmokeAnimation();

    //建造完成，可以创建自己的显示部件
    onBuildFinished();

    m_isBuilt = true;

    qDebug() << "Tower build finished";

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

    QPointF towerCenter = sceneBoundingRect().center();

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

//外部建造接口
void BaseTower::buildTower()
{
    if (m_isBuilt) {
        return;
    }

    if (m_buildTimer && m_buildTimer->isActive()) {
        return;
    }

    startBuildAnimation();
}

//外部升级接口
void BaseTower::upgradeTower()
{
    updateTower();
}

// 部拆除接口：停止计时器、移出场景、延迟删除自身
void BaseTower::demolishTower()
{
    stopTowerTimers();

    setEnabled(false);
    setVisible(false);

    if (scene()) {
        scene()->removeItem(this);
    }

    deleteLater();
}

