#include "archer_tower_lv1.h"
#include "arrow.h"
#include "base_enemy.h"
#include "sound_manager.h"

#include <QPixmap>
#include <QGraphicsScene>
#include <QDebug>
#include <QTransform>

ArcherTowerLv1::ArcherTowerLv1(QGraphicsItem *parent)
    : BaseTower(parent),
    m_shooter1(nullptr),
    m_shooter2(nullptr),
    m_shooterAnimTimer(new QTimer(this)),
    m_currentShooter(nullptr),
    m_shooterFrameIndex(0),
    m_shootTag(1),
    m_currentFlipX(false)
{
    connect(m_shooterAnimTimer, &QTimer::timeout,
            this, &ArcherTowerLv1::updateShooterAnimation);

    initTower();
}

QPixmap ArcherTowerLv1::towerFrame(int x, int y, int w, int h, bool rotated) const
{
    QPixmap sheet(":/assets/towers-hd.png");

    if (sheet.isNull()) {
        qDebug() << "Failed to load towers-hd.png";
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

ArcherTowerLv1::~ArcherTowerLv1()
{
    if (m_shooterAnimTimer) {
        m_shooterAnimTimer->stop();
        m_shooterAnimTimer->disconnect();
    }
}

void ArcherTowerLv1::initTower()
{
    applyLevelStats();

    loadShooterFrames();

    // 建造动画由 BaseTower 统一处理
    startBuildAnimation();
}

void ArcherTowerLv1::applyLevelStats()
{
    QPixmap towerPixmap;

    if (level() <= 1) {
    setTowerStats(
        ARCHER_1,   // 类型
        1,          // 等级
        8,          // 攻击力
        160.0,      // 攻击范围
        70,         // 建造价格
        100,        // 升级价格
        180.0,      // 下一级攻击范围
        1000        // 攻击间隔，单位 ms
        );
        towerPixmap = loadTowerFrame(1419, 570, 68, 108, true);
    } else if (level() == 2) {
        setTowerStats(ARCHER_2, 2, 14, 185.0, 70, 140, 210.0, 850);
        towerPixmap = loadTowerFrame(623, 683, 68, 108, true);
    } else {
        setTowerStats(ARCHER_3, 3, 22, 215.0, 70, 0, 215.0, 700);
        towerPixmap = loadTowerFrame(1801, 570, 76, 108, true);
    }

    if (towerPixmap.isNull()) {
        qDebug() << "Failed to load archer tower frame from towers-hd.png";
    }

    setPixmap(towerPixmap);
    setScale(1.0);

    //设置旋转中心
    setTransformOriginPoint(boundingRect().center());
    alignToBasePosition();
}

void ArcherTowerLv1::updateTower()
{
    if (level() >= 3) {
        return;
    }

    if (m_shooterAnimTimer) {
        m_shooterAnimTimer->stop();
    }
    m_currentShooter = nullptr;
    m_currentShooterFrames.clear();

    int nextLevel = level() + 1;
    setTowerStats(nextLevel == 2 ? ARCHER_2 : ARCHER_3,
                  nextLevel,
                  nextLevel == 2 ? 14 : 22,
                  nextLevel == 2 ? 185.0 : 215.0,
                  buildMoney(),
                  nextLevel == 2 ? 140 : 0,
                  nextLevel == 2 ? 210.0 : 215.0,
                  nextLevel == 2 ? 850 : 700);
    applyLevelStats();

    if (m_shooter1) {
        delete m_shooter1;
        m_shooter1 = nullptr;
    }
    if (m_shooter2) {
        delete m_shooter2;
        m_shooter2 = nullptr;
    }
    startBuildAnimation();
}

void ArcherTowerLv1::onBuildFinished()
{
    //建造完成后再创建两个弓箭手，避免施工图阶段就显示
    createShooters();
    SoundManager::playArcherReady();
}

void ArcherTowerLv1::loadShooterFrames()
{
    m_shootDownFrames.clear();
    m_shootTopFrames.clear();


    m_shootDownFrames << towerFrame(1553, 1719, 24, 20, false); // 0001
    m_shootDownFrames << towerFrame(1991, 1439, 22, 24, true);  // 0002
    m_shootDownFrames << towerFrame(1047, 2031, 26, 16, true);  // 0003
    m_shootDownFrames << towerFrame(1701, 1887, 26, 16, true);  // 0006
    m_shootDownFrames << towerFrame(1701, 1965, 26, 20, true);  // 0008
    m_shootDownFrames << towerFrame(1825, 1627, 26, 20, true);  // 0010

    m_shootTopFrames << towerFrame(1785, 1681, 16, 26, false);  // 0011
    m_shootTopFrames << towerFrame(1663, 1565, 16, 26, false);  // 0014
    m_shootTopFrames << towerFrame(1417, 1619, 20, 26, false);  // 0016
    m_shootTopFrames << towerFrame(1417, 1945, 20, 26, false);  // 0018
}

void ArcherTowerLv1::createShooters()
{
    if (m_shooter1 || m_shooter2 || m_shootDownFrames.isEmpty()) {
        return;
    }

    QPixmap idlePixmap = m_shootDownFrames.first();

    m_shooter1 = new QGraphicsPixmapItem(idlePixmap, this);
    m_shooter2 = new QGraphicsPixmapItem(idlePixmap, this);

    //位于图片中心，方便翻转和换帧
    m_shooter1->setOffset(-idlePixmap.width() / 2.0, -idlePixmap.height() / 2.0);
    m_shooter2->setOffset(-idlePixmap.width() / 2.0, -idlePixmap.height() / 2.0);


    //换算到塔图片顶部坐标系。
    qreal towerW = pixmap().width();
    qreal towerH = pixmap().height();

    m_shooter1->setPos(towerW / 2.0 - 5, towerH / 2.0 - 25);
    m_shooter2->setPos(towerW / 2.0 + 25, towerH / 2.0 - 25);

    m_shooter1->setZValue(10);
    m_shooter2->setZValue(10);

    m_shootTag = 1;
}

void ArcherTowerLv1::attackEnemy(BaseEnemy *enemy)
{
    if (!enemy || !scene()) {
        return;
    }

    QPointF towerCenter = basePosition();
    QPointF enemyCenter = enemy->centerPos();

    bool enemyOnLeft = enemyCenter.x() < towerCenter.x();
    bool enemyOnTop = enemyCenter.y() < towerCenter.y();

    QGraphicsPixmapItem *currentShooter = nullptr;
    QPointF arrowStartPos;

    //两个弓箭手轮流射击
    if (m_shootTag == 1) {
        currentShooter = m_shooter1;
        m_shootTag = 2;
    } else {
        currentShooter = m_shooter2;
        m_shootTag = 1;
    }

    if (currentShooter) {
        QVector<QPixmap> frames = enemyOnTop ? m_shootTopFrames : m_shootDownFrames;

        //敌人在左边时，弓箭手水平翻转
        playShooterAnimation(currentShooter, frames, enemyOnLeft);

        arrowStartPos = currentShooter->scenePos();
    } else {
        arrowStartPos = towerCenter;
    }

    //播放弓箭释放音效
    SoundManager::playArrowRelease();

    Arrow *arrow = new Arrow();
    arrow->setDamage(force());
    arrow->setTarget(enemy);
    arrow->setPos(arrowStartPos);

    scene()->addItem(arrow);
    arrow->startMove();
}

void ArcherTowerLv1::playShooterAnimation(QGraphicsPixmapItem *shooter,
                                          const QVector<QPixmap> &frames,
                                          bool flipX)
{
    if (!shooter || frames.isEmpty()) {
        return;
    }

    //如果上一段动画没播完，先停掉
    if (m_shooterAnimTimer->isActive()) {
        m_shooterAnimTimer->stop();
    }

    m_currentShooter = shooter;
    m_currentShooterFrames = frames;
    m_currentFlipX = flipX;
    m_shooterFrameIndex = 0;

    QPixmap firstFrame = m_currentShooterFrames.first();

    if (m_currentFlipX) {
        firstFrame = firstFrame.transformed(QTransform().scale(-1, 1),
                                            Qt::SmoothTransformation);
    }

    m_currentShooter->setPixmap(firstFrame);
    m_currentShooter->setOffset(-firstFrame.width() / 2.0,
                                -firstFrame.height() / 2.0);

    //射击动画帧率，越小越快
    m_shooterAnimTimer->start(70);
}

void ArcherTowerLv1::updateShooterAnimation()
{
    if (!m_currentShooter || m_currentShooterFrames.isEmpty()) {
        m_shooterAnimTimer->stop();
        return;
    }

    m_shooterFrameIndex++;

    if (m_shooterFrameIndex >= m_currentShooterFrames.size()) {
        m_shooterAnimTimer->stop();

        //动画结束后恢复第一帧待机状态
        QPixmap idlePixmap = m_shootDownFrames.isEmpty()
                                 ? QPixmap()
                                 : m_shootDownFrames.first();

        if (!idlePixmap.isNull()) {
            m_currentShooter->setPixmap(idlePixmap);
            m_currentShooter->setOffset(-idlePixmap.width() / 2.0,
                                        -idlePixmap.height() / 2.0);
        }

        m_currentShooter = nullptr;
        return;
    }

    QPixmap frame = m_currentShooterFrames[m_shooterFrameIndex];

    if (m_currentFlipX) {
        frame = frame.transformed(QTransform().scale(-1, 1),
                                  Qt::SmoothTransformation);
    }

    m_currentShooter->setPixmap(frame);
    m_currentShooter->setOffset(-frame.width() / 2.0,
                                -frame.height() / 2.0);
}
