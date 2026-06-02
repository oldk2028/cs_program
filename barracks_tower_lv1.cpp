#include "barracks_tower_lv1.h"
#include "barrack_soldier.h"
#include "base_enemy.h"
#include "sound_manager.h"

#include <QGraphicsScene>
#include <QGraphicsTextItem>
#include <QLineF>
#include <QPainter>
#include <QColor>
#include <QDebug>

//初始化一级兵营对象，连接补兵计时器和门帘动画计时器
BarracksTowerLv1::BarracksTowerLv1(QGraphicsItem *parent)
    : BaseTower(parent),
    m_replenishTimer(new QTimer(this)),
    m_doorTimer(new QTimer(this)),
    m_doorFrameSequence({1, 2, 3, 4, 4, 4, 3, 2, 1}),
    m_doorFrameIndex(0)
{
    initTower();

    connect(m_replenishTimer, &QTimer::timeout,
            this, &BarracksTowerLv1::replenishSoldiers);

    connect(m_doorTimer, &QTimer::timeout,
            this, &BarracksTowerLv1::updateDoorAnimation);
}

//销毁兵营前停止自身计时器
BarracksTowerLv1::~BarracksTowerLv1()
{
    if (m_replenishTimer) {
        m_replenishTimer->stop();
        m_replenishTimer->disconnect();
    }

    if (m_doorTimer) {
        m_doorTimer->stop();
        m_doorTimer->disconnect();
    }
}

//初始化一级兵营的数值、正式图像和建造动画
void BarracksTowerLv1::initTower()
{
    setTowerStats(
        BARRACKS_1,
        1,
        5,          //士兵伤害
        130.0,      //兵营警戒范围
        70,
        110,
        150.0,
        300         //每300ms检查一次附近敌人
        );

    setPixmap(barracksPixmap(1));
    setOffset(-pixmap().width() / 2.0, -pixmap().height() / 2.0);
    setTransformOriginPoint(boundingRect().center());

    startBuildAnimation();
}


//根据门帘帧号合成一级兵营完整图片
QPixmap BarracksTowerLv1::barracksPixmap(int doorFrame) const
{
    QPixmap result(128, 108);
    result.fill(Qt::transparent);

    QPainter painter(&result);

    // tower_barracks_lvl1_layer1_0001.png
    QPixmap baseLayer = loadTowerFrame(1820, 92, 72, 96, true);
    if (!baseLayer.isNull()) {
        painter.drawPixmap(4, 32, baseLayer);
    }

    QPixmap doorLayer;

    switch (doorFrame) {
    case 1:
        //0001.png
        doorLayer = loadTowerFrame(2007, 1233, 20, 18, true);
        break;
    case 2:
        //0002.png
        doorLayer = loadTowerFrame(1541, 1233, 16, 18, true);
        break;
    case 3:
        //0003.png
        doorLayer = loadTowerFrame(1027, 2035, 18, 10, false);
        break;
    case 4:
    default:
        //0004.png
        doorLayer = loadTowerFrame(140, 502, 4, 18, true);
        break;
    }

    if (!doorLayer.isNull()) {
        painter.drawPixmap(55, 76, doorLayer);
    }

    painter.end();
    return result;
}


//建造完成后创建士兵，并启动补兵计时器
void BarracksTowerLv1::onBuildFinished()
{
    setPixmap(barracksPixmap(1));
    setOffset(-pixmap().width() / 2.0, -pixmap().height() / 2.0);

    SoundManager::playBarrackReady();

    createSoldiers();
    startDoorAnimation();

    if (!m_replenishTimer->isActive()) {
        m_replenishTimer->start(8000);
    }

    qDebug() << "BarracksTowerLv1 build finished, soldiers created";
}

//播放一次门帘动画
void BarracksTowerLv1::startDoorAnimation()
{
    SoundManager::playTowerOpenDoor();

    m_doorFrameIndex = 0;

    if (m_doorTimer && !m_doorTimer->isActive()) {
        m_doorTimer->start(70);
    }
}

// 更新兵营门帘帧
void BarracksTowerLv1::updateDoorAnimation()
{
    if (m_doorFrameIndex >= m_doorFrameSequence.size()) {
        m_doorTimer->stop();

        setPixmap(barracksPixmap(1));
        setOffset(-pixmap().width() / 2.0, -pixmap().height() / 2.0);
        return;
    }

    int frame = m_doorFrameSequence[m_doorFrameIndex];
    setPixmap(barracksPixmap(frame));
    setOffset(-pixmap().width() / 2.0, -pixmap().height() / 2.0);

    ++m_doorFrameIndex;
}
//创建士兵，从门帘出发
void BarracksTowerLv1::createSoldiers()
{
    if (!m_soldiers.isEmpty()) {
        return;
    }

    QPointF towerCenter = sceneBoundingRect().center();

    m_rallyPoint = towerCenter + QPointF(0, 85);

    QVector<QPointF> startPositions = {
        towerCenter + QPointF(-18, 18),
        towerCenter + QPointF(0, 24),
        towerCenter + QPointF(18, 18)
    };

    for (int i = 0; i < 3; ++i) {
        BarrackSoldier *soldier = new BarrackSoldier(this);
        soldier->setScenePosition(startPositions[i]);

        m_soldiers.append(soldier);
    }

    updateSoldierHomePositions();

    for (BarrackSoldier *soldier : m_soldiers) {
        if (soldier) {
            soldier->moveToHome();
        }
    }
}

//外部设置集结点接口，鼠标点击逻辑以后只需要调用这个函数
void BarracksTowerLv1::setRallyPoint(const QPointF &scenePoint)
{
    if (!isBuilt()) {
        return;
    }

    m_rallyPoint = scenePoint;
    updateSoldierHomePositions();

    for (BarrackSoldier *soldier : m_soldiers) {
        if (!soldier || soldier->isDead() || soldier->isFighting()) {
            continue;
        }

        soldier->moveToHome();
    }
}

//返回当前集结点
QPointF BarracksTowerLv1::rallyPoint() const
{
    return m_rallyPoint;
}

void BarracksTowerLv1::updateSoldierHomePositions()
{
    QVector<QPointF> offsets = {
        QPointF(-22, 0),
        QPointF(22, 0),
        QPointF(0, 24)
    };

    for (int i = 0; i < m_soldiers.size() && i < offsets.size(); ++i) {
        if (m_soldiers[i]) {
            m_soldiers[i]->setHomeScenePos(m_rallyPoint + offsets[i]);
        }
    }
}

BarrackSoldier *BarracksTowerLv1::findAvailableSoldier() const
{
    for (BarrackSoldier *soldier : m_soldiers) {
        if (soldier && soldier->isAvailable()) {
            return soldier;
        }
    }

    return nullptr;
}

BaseEnemy *BarracksTowerLv1::findEnemyForSoldier() const
{
    if (!scene()) {
        return nullptr;
    }

    BaseEnemy *targetEnemy = nullptr;
    qreal nearestDistance = scope();

    for (QGraphicsItem *item : scene()->items()) {
        BaseEnemy *enemy = dynamic_cast<BaseEnemy *>(item);

        if (!enemy || enemy->isDead() || enemy->isBlocked()) {
            continue;
        }

        qreal distance = QLineF(m_rallyPoint, enemy->centerPos()).length();

        if (distance <= scope() && distance < nearestDistance) {
            nearestDistance = distance;
            targetEnemy = enemy;
        }
    }

    return targetEnemy;
}

void BarracksTowerLv1::attackEnemy(BaseEnemy *enemy)
{
    Q_UNUSED(enemy);

    BarrackSoldier *soldier = findAvailableSoldier();

    if (!soldier) {
        return;
    }

    BaseEnemy *targetEnemy = findEnemyForSoldier();

    if (!targetEnemy) {
        return;
    }

    soldier->interceptEnemy(targetEnemy);
}

//定期补充死亡士兵，一次只补一个
void BarracksTowerLv1::replenishSoldiers()
{
    if (m_soldiers.isEmpty()) {
        return;
    }

    QPointF towerCenter = sceneBoundingRect().center();

    for (int i = 0; i < m_soldiers.size(); ++i) {
        BarrackSoldier *soldier = m_soldiers[i];

        if (!soldier || !soldier->isDead()) {
            continue;
        }

        QPointF revivePos = towerCenter + QPointF((i - 1) * 16, 20);
        soldier->revive(revivePos);

        startDoorAnimation();

        qDebug() << "Barrack soldier revived";
        break;
    }
}


void BarracksTowerLv1::updateTower()
{
    if (level() >= 3) {
        return;
    }

    const int nextLevel = level() + 1;
    setTowerStats(nextLevel == 2 ? BARRACKS_2 : BARRACKS_3,
                  nextLevel,
                  nextLevel == 2 ? 8 : 12,
                  nextLevel == 2 ? 150.0 : 175.0,
                  buildMoney(),
                  nextLevel == 2 ? 180 : 0,
                  nextLevel == 2 ? 175.0 : 175.0,
                  nextLevel == 2 ? 260 : 220);

    setPixmap(barracksPixmap(1));
    setTransformOriginPoint(boundingRect().center());
    alignToBasePosition();
    updateSoldierHomePositions();
    startBuildAnimation();
}

void BarracksTowerLv1::showUpdateMenu()
{
    if (m_isUpdateMenuShown) {
        return;
    }

    m_isUpdateMenuShown = true;

    QGraphicsTextItem *menuText = new QGraphicsTextItem(this);
    menuText->setPlainText(QString("Upgrade: %1").arg(updateMoney()));
    menuText->setDefaultTextColor(Qt::yellow);
    menuText->setPos(-35, -60);
}

//拆除兵营前停止补兵、门帘动画和士兵战斗逻辑，然后交给基类移除
void BarracksTowerLv1::demolishTower()
{
    if (m_replenishTimer) {
        m_replenishTimer->stop();
    }

    if (m_doorTimer) {
        m_doorTimer->stop();
    }

    for (BarrackSoldier *soldier : m_soldiers) {
        if (!soldier) {
            continue;
        }

        soldier->hide();
        soldier->setEnabled(false);
    }

    m_soldiers.clear();

    BaseTower::demolishTower();
}
