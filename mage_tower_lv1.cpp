#include "mage_tower_lv1.h"
#include "magic_bolt.h"
#include "base_enemy.h"
#include "sound_manager.h"

#include <QGraphicsScene>
#include <QTransform>
#include <QDebug>

MageTowerLv1::MageTowerLv1(QGraphicsItem *parent)
    : BaseTower(parent),
    m_shooter(nullptr),
    m_shooterAnimTimer(new QTimer(this)),
    m_shineTimer(new QTimer(this)),
    m_shooterFrameIndex(0),
    m_shineFrameIndex(0)
{
    connect(m_shooterAnimTimer, &QTimer::timeout,
            this, &MageTowerLv1::updateShooterAnimation);

    connect(m_shineTimer, &QTimer::timeout,
            this, &MageTowerLv1::updateShineAnimation);

    initTower();
}

MageTowerLv1::~MageTowerLv1()
{
    if (m_shooterAnimTimer) {
        m_shooterAnimTimer->stop();
        m_shooterAnimTimer->disconnect();
    }

    if (m_shineTimer) {
        m_shineTimer->stop();
        m_shineTimer->disconnect();
    }
}

QPixmap MageTowerLv1::towerFrame(int x, int y, int w, int h, bool rotated) const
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

void MageTowerLv1::initTower()
{

    setTowerStats(
        MAGE_1,     // 类型
        1,          // 等级
        15,         // 攻击力，对应 MageBolt maxForce
        160.0,      // 攻击范围
        100,        // 建造价格
        160,        // 升级价格
        160.0,      // 下一级范围暂时占位
        2000        // 攻击间隔，单位 ms
        );

    QPixmap towerPixmap = towerFrame(1494, 0, 70, 90, true);

    if (towerPixmap.isNull()) {
        qDebug() << "Failed to load mage_lvl1_0001";
    }

    setPixmap(towerPixmap);
    setScale(1.0);
    setTransformOriginPoint(boundingRect().center());

    loadMageFrames();

    //建造动画
    startBuildAnimation();
}

QPixmap MageTowerLv1::buildPixmap() const
{
    return towerFrame(1095, 1083, 72, 42, false);
}

void MageTowerLv1::onBuildFinished()
{
    //建造完成后创建法师
    createShooter();

    //法师塔专属建造完成音效
    SoundManager::playMageReady();
}

void MageTowerLv1::updateTower()
{
    if (level() >= 3) {
        return;
    }

    const int nextLevel = level() + 1;
    setTowerStats(nextLevel == 2 ? MAGE_2 : MAGE_3,
                  nextLevel,
                  nextLevel == 2 ? 24 : 36,
                  nextLevel == 2 ? 180.0 : 205.0,
                  buildMoney(),
                  nextLevel == 2 ? 220 : 0,
                  nextLevel == 2 ? 205.0 : 205.0,
                  nextLevel == 2 ? 1700 : 1400);

    if (m_shooter) {
        delete m_shooter;
        m_shooter = nullptr;
    }

    QPixmap towerPixmap = towerFrame(1494, 0, 70, 90, true);
    if (!towerPixmap.isNull()) {
        setPixmap(towerPixmap);
        setTransformOriginPoint(boundingRect().center());
        alignToBasePosition();
    }

    startBuildAnimation();
}

void MageTowerLv1::loadMageFrames()
{
    m_shineFrames.clear();
    m_shootDownFrames.clear();
    m_shootUpFrames.clear();

    m_shineFrames << towerFrame(1494, 0, 70, 90, true); // mage_lvl1_0001
    m_shineFrames << towerFrame(1672, 0, 70, 90, true); // mage_lvl1_0003
    m_shineFrames << towerFrame(272, 0, 70, 90, true);  // mage_lvl1_0005
    m_shineFrames << towerFrame(1296, 0, 70, 90, true); // mage_lvl1_0007
    m_shineFrames << towerFrame(796, 0, 70, 90, true);  // mage_lvl1_0011

    m_shootDownFrames << towerFrame(1329, 1705, 28, 22, true);   // mage_shooter_0001
    m_shootDownFrames << towerFrame(1821, 1787, 20, 28, false);  // mage_shooter_0002
    m_shootDownFrames << towerFrame(1553, 1899, 24, 26, false);  // mage_shooter_0003
    m_shootDownFrames << towerFrame(2013, 1681, 26, 26, false);  // mage_shooter_0004
    m_shootDownFrames << towerFrame(1771, 1289, 28, 34, false);  // mage_shooter_0006
    m_shootDownFrames << towerFrame(1293, 1587, 34, 28, true);   // mage_shooter_0007
    m_shootDownFrames << towerFrame(1775, 1495, 30, 34, false);  // mage_shooter_0008
    m_shootDownFrames << towerFrame(1919, 1325, 36, 30, true);   // mage_shooter_0010
    m_shootDownFrames << towerFrame(1729, 1895, 30, 26, true);   // mage_shooter_0012
    m_shootDownFrames << towerFrame(1609, 1761, 28, 22, true);   // mage_shooter_0014

    m_shootUpFrames << towerFrame(1671, 1765, 28, 20, true);     // mage_shooter_0017
    m_shootUpFrames << towerFrame(1899, 1681, 22, 26, false);    // mage_shooter_0018
    m_shootUpFrames << towerFrame(1617, 1565, 26, 26, false);    // mage_shooter_0019
    m_shootUpFrames << towerFrame(1741, 1289, 28, 34, false);    // mage_shooter_0021
    m_shootUpFrames << towerFrame(1883, 1357, 28, 36, false);    // mage_shooter_0022
    m_shootUpFrames << towerFrame(1977, 1357, 28, 36, false);    // mage_shooter_0023
    m_shootUpFrames << towerFrame(1169, 1483, 38, 30, true);     // mage_shooter_0025
    m_shootUpFrames << towerFrame(1609, 1531, 26, 32, false);    // mage_shooter_0027
    m_shootUpFrames << towerFrame(1329, 1657, 28, 22, true);     // mage_shooter_0029
}

void MageTowerLv1::createShooter()
{
    if (m_shooter || m_shootDownFrames.isEmpty()) {
        return;
    }

    QPixmap idlePixmap = m_shootDownFrames.first();

    m_shooter = new QGraphicsPixmapItem(idlePixmap, this);

    //坐标点位于图片中心，方便换帧
    m_shooter->setOffset(-idlePixmap.width() / 2.0,
                         -idlePixmap.height() / 2.0);

    qreal towerW = pixmap().width();
    qreal towerH = pixmap().height();

    m_shooter->setPos(towerW / 2.0 + 8,
                      towerH / 2.0 - 34);

    m_shooter->setZValue(10);
}

void MageTowerLv1::attackEnemy(BaseEnemy *enemy)
{
    if (!enemy || !scene()) {
        return;
    }

    QPointF towerCenter = sceneBoundingRect().center();
    QPointF enemyCenter = enemy->centerPos();

    bool enemyOnTop = enemyCenter.y() < towerCenter.y();

    //播放塔身闪光动画
    playShineAnimation();

    //播放法师施法动画
    playShooterAnimation(enemyOnTop ? m_shootUpFrames : m_shootDownFrames);

    //播放法师攻击音效
    SoundManager::playMageShot();

    QPointF boltStartPos = towerCenter;

    if (m_shooter) {
        boltStartPos = m_shooter->scenePos();
    }

    //创建魔法弹并直线追踪敌人
    MagicBolt *bolt = new MagicBolt();
    bolt->setDamage(force());
    bolt->setTarget(enemy);
    bolt->setPos(boltStartPos);

    scene()->addItem(bolt);
    bolt->startMove();
}

void MageTowerLv1::playShooterAnimation(const QVector<QPixmap> &frames)
{
    if (!m_shooter || frames.isEmpty()) {
        return;
    }

    if (m_shooterAnimTimer->isActive()) {
        m_shooterAnimTimer->stop();
    }

    m_currentShooterFrames = frames;
    m_shooterFrameIndex = 0;

    QPixmap firstFrame = m_currentShooterFrames.first();

    m_shooter->setPixmap(firstFrame);
    m_shooter->setOffset(-firstFrame.width() / 2.0,
                         -firstFrame.height() / 2.0);

    m_shooterAnimTimer->start(60);
}

void MageTowerLv1::updateShooterAnimation()
{
    if (!m_shooter || m_currentShooterFrames.isEmpty()) {
        m_shooterAnimTimer->stop();
        return;
    }

    m_shooterFrameIndex++;

    if (m_shooterFrameIndex >= m_currentShooterFrames.size()) {
        m_shooterAnimTimer->stop();

        //动画结束后恢复待机帧
        if (!m_shootDownFrames.isEmpty()) {
            QPixmap idlePixmap = m_shootDownFrames.first();
            m_shooter->setPixmap(idlePixmap);
            m_shooter->setOffset(-idlePixmap.width() / 2.0,
                                 -idlePixmap.height() / 2.0);
        }

        return;
    }

    QPixmap frame = m_currentShooterFrames[m_shooterFrameIndex];

    m_shooter->setPixmap(frame);
    m_shooter->setOffset(-frame.width() / 2.0,
                         -frame.height() / 2.0);
}

void MageTowerLv1::playShineAnimation()
{
    if (m_shineFrames.isEmpty()) {
        return;
    }

    if (m_shineTimer->isActive()) {
        m_shineTimer->stop();
    }

    m_shineFrameIndex = 0;
    setPixmap(m_shineFrames.first());
    setTransformOriginPoint(boundingRect().center());

    m_shineTimer->start(70);
}

void MageTowerLv1::updateShineAnimation()
{
    if (m_shineFrames.isEmpty()) {
        m_shineTimer->stop();
        return;
    }

    m_shineFrameIndex++;

    if (m_shineFrameIndex >= m_shineFrames.size()) {
        m_shineTimer->stop();

        //闪光结束后恢复普通塔身
        setPixmap(m_shineFrames.first());
        setTransformOriginPoint(boundingRect().center());
        return;
    }

    setPixmap(m_shineFrames[m_shineFrameIndex]);
    setTransformOriginPoint(boundingRect().center());
}
