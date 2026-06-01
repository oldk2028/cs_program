#include "barrack_soldier.h"
#include "base_enemy.h"
#include "sound_manager.h"


#include <QPainter>
#include <QColor>
#include <QtMath>
#include <QGraphicsItem>
#include <QTransform>
#include <QDebug>


//初始化一级兵营士兵的数值、计时器和正式动画帧
BarrackSoldier::BarrackSoldier(QGraphicsItem *parent)
    : QObject(),
    QGraphicsPixmapItem(parent),
    m_hp(50),
    m_maxHp(50),
    m_damage(5),
    m_speed(2.2),
    m_state(Waiting),
    m_targetEnemy(nullptr),
    m_moveTimer(new QTimer(this)),
    m_attackTimer(new QTimer(this)),
    m_enemyAttackTimer(new QTimer(this)),
    m_animationTimer(new QTimer(this)),
    m_isBlockingTarget(false),
    m_facingLeft(false),
    m_isAttackSwinging(false),
    m_hasDealtDamageThisSwing(false),
    m_attackHitFrame(1),        //攻击动画时出伤
    m_attackIntervalMs(1400),   //士兵每1.4秒攻击一次
    m_attackFrameSequence({0, 1, 2, 1, 0}),
    m_hpBarBackground(nullptr),
    m_hpBar(nullptr),
    m_animationFrameIndex(0),
    m_isFightSoundPlaying(false)
{
    loadFrames();

    if (!m_idleFrames.isEmpty()) {
        setPixmap(m_idleFrames.first());
    }

    setOffset(-pixmap().width() / 2.0, -pixmap().height() / 2.0);
    setZValue(30);

    //士兵血条背景
    m_hpBarBackground = new QGraphicsRectItem(this);
    m_hpBarBackground->setRect(-16, -20, 32, 4);
    m_hpBarBackground->setBrush(QBrush(Qt::darkGray));
    m_hpBarBackground->setPen(Qt::NoPen);
    m_hpBarBackground->setZValue(100);

    //士兵血条本体
    m_hpBar = new QGraphicsRectItem(this);
    m_hpBar->setRect(-16, -20, 32, 4);
    m_hpBar->setBrush(QBrush(Qt::green));
    m_hpBar->setPen(Qt::NoPen);
    m_hpBar->setZValue(101);

    updateHpBar();

    connect(m_moveTimer, &QTimer::timeout,
            this, &BarrackSoldier::updateMove);

    //士兵攻击计时器
    connect(m_attackTimer, &QTimer::timeout,
            this, &BarrackSoldier::startAttackSwing);

    //敌人攻击计时器
    connect(m_enemyAttackTimer, &QTimer::timeout,
            this, &BarrackSoldier::enemyAttackSoldier);

    connect(m_animationTimer, &QTimer::timeout,
            this, &BarrackSoldier::updateAnimation);

    //普通动画刷新速度
    m_animationTimer->start(100);
}

//销毁士兵前解除阻挡关系，并停止所有计时器
BarrackSoldier::~BarrackSoldier()
{
    releaseTarget();

    if (m_moveTimer) {
        m_moveTimer->stop();
        m_moveTimer->disconnect();
    }

    if (m_attackTimer) {
        m_attackTimer->stop();
        m_attackTimer->disconnect();
    }

    if (m_enemyAttackTimer) {
        m_enemyAttackTimer->stop();
        m_enemyAttackTimer->disconnect();
    }

    if (m_animationTimer) {
        m_animationTimer->stop();
        m_animationTimer->disconnect();
    }
}

QPixmap BarrackSoldier::soldierFrame(int x, int y, int w, int h,
                                     bool rotated,
                                     int sourceW, int sourceH,
                                     int drawX, int drawY,
                                     int drawW, int drawH) const
{
    QPixmap part = m_spriteSheet.copy(x, y, w, h);

    if (rotated) {
        part = part.transformed(QTransform().rotate(-90), Qt::SmoothTransformation);
    }

    QPixmap frame(sourceW, sourceH);
    frame.fill(Qt::transparent);

    QPainter painter(&frame);
    painter.drawPixmap(drawX, drawY, drawW, drawH, part);
    painter.end();

    return frame;
}

//加载移动、攻击、死亡动画帧
void BarrackSoldier::loadFrames()
{
    m_spriteSheet = QPixmap(":/assets/towers-hd.png");

    if (m_spriteSheet.isNull()) {
        qDebug() << "Failed to load towers-hd.png for BarrackSoldier";
        return;
    }

    m_idleFrames = {
        soldierFrame(1985, 1787, 20, 28, false, 112, 64, 46, 29, 20, 28)
};

    for (const QPixmap &frame : m_idleFrames) {
        m_idleLeftFrames.push_back(frame.transformed(QTransform().scale(-1, 1)));
    }


    m_walkRightFrames = {
        soldierFrame(1985, 1787, 20, 28, false, 112, 64, 46, 29, 20, 28),
        soldierFrame(1761, 1947, 26, 20, true,  112, 64, 46, 30, 20, 26),
        soldierFrame(1789, 1817, 20, 28, false, 112, 64, 46, 28, 20, 28),
        soldierFrame(1241, 1809, 30, 20, true,  112, 64, 46, 27, 20, 30),
        soldierFrame(1417, 1681, 20, 28, false, 112, 64, 46, 29, 20, 28),
        soldierFrame(2021, 1565, 20, 26, false, 112, 64, 46, 31, 20, 26)
    };

    for (const QPixmap &frame : m_walkRightFrames) {
        m_walkLeftFrames.push_back(frame.transformed(QTransform().scale(-1, 1)));
    }

    m_attackRightFrames = {
        soldierFrame(1579, 1659, 28, 28, false, 112, 64, 37, 28, 28, 28),
        soldierFrame(1871, 528,  32, 40, true,  112, 64, 40, 25, 40, 32),
        soldierFrame(1579, 1915, 28, 26, false, 112, 64, 47, 31, 28, 26)
    };

    for (const QPixmap &frame : m_attackRightFrames) {
        m_attackLeftFrames.push_back(frame.transformed(QTransform().scale(-1, 1)));
    }

    m_deathFrames = {
        soldierFrame(1417, 2001, 20, 28, false, 112, 64, 46, 29, 20, 28),
        soldierFrame(1393, 1627, 22, 26, false, 112, 64, 38, 30, 22, 26),
        soldierFrame(1895, 1465, 22, 28, false, 112, 64, 36, 29, 22, 28),
        soldierFrame(1841, 1439, 26, 24, true,  112, 64, 34, 31, 24, 26),
        soldierFrame(1755, 1233, 28, 18, false, 112, 64, 31, 41, 28, 18),
        soldierFrame(130,  1556, 14, 30, true,  112, 64, 29, 46, 30, 14)
    };
}
//把坐标转换为父图元局部坐标，保证士兵作为兵营子物体也能正确移动
void BarrackSoldier::setScenePosition(const QPointF &scenePos)
{
    if (parentItem()) {
        setPos(parentItem()->mapFromScene(scenePos));
    } else {
        setPos(scenePos);
    }
}

//设置士兵的集结点站位，士兵空闲时会回到这里
void BarrackSoldier::setHomeScenePos(const QPointF &scenePos)
{
    m_homeScenePos = scenePos;
}

//空闲士兵返回自己的集结点，死亡或战斗中不会强制返回
void BarrackSoldier::moveToHome()
{
    if (m_state == Dead || m_state == Fighting) {
        return;
    }

    moveToScenePoint(m_homeScenePos);
}

//让士兵移动到指定坐标，通常用于返回集结点
void BarrackSoldier::moveToScenePoint(const QPointF &scenePos)
{
    if (m_state == Dead) {
        return;
    }

    releaseTarget();

    m_destinationScenePos = scenePos;
    m_state = Moving;
    m_animationFrameIndex = 0;

    if (!m_moveTimer->isActive()) {
        m_moveTimer->start(16);
    }
}

//士兵开始追击敌人，到达敌人中心点后进入战斗状态
void BarrackSoldier::interceptEnemy(BaseEnemy *enemy)
{
    if (!enemy || enemy->isDead() || m_state == Dead) {
        return;
    }

    releaseTarget();

    m_targetEnemy = enemy;
    QPointF enemyPos = enemy->centerPos();

    const qreal sideOffset = 20.0;//微调左右距离
    const qreal yOffset = -8.0;//微调上下距离

    qreal dxToEnemy = enemyPos.x() - scenePos().x();
    m_facingLeft = dxToEnemy < 0;

    m_destinationScenePos = enemyPos + QPointF(m_facingLeft ? sideOffset : -sideOffset,
                                               yOffset);

    m_state = Moving;
    m_animationFrameIndex = 0;

    if (!m_moveTimer->isActive()) {
        m_moveTimer->start(16);
    }
}

//根据目标点更新士兵位置，若追到敌人则切换到战斗
void BarrackSoldier::updateMove()
{
    if (m_state == Dead) {
        m_moveTimer->stop();
        return;
    }

    if (!m_targetEnemy.isNull()) {
        if (m_targetEnemy->isDead()) {
            releaseTarget();
            moveToHome();
            return;
        }

        QPointF enemyPos = m_targetEnemy->centerPos();
        const qreal sideOffset = 20.0;//微调左右距离
        const qreal yOffset = -8.0;//微调上下距离

        qreal dxToEnemy = enemyPos.x() - scenePos().x();
        m_facingLeft = dxToEnemy < 0;

        m_destinationScenePos = enemyPos + QPointF(m_facingLeft ? sideOffset : -sideOffset,
                                                   yOffset);

    }

    QPointF current = scenePos();
    qreal dx = m_destinationScenePos.x() - current.x();
    qreal dy = m_destinationScenePos.y() - current.y();
    qreal distance = qSqrt(dx * dx + dy * dy);

    setFacingByDelta(dx);

    if (distance <= m_speed) {
        setScenePosition(m_destinationScenePos);

        if (!m_targetEnemy.isNull() && !m_targetEnemy->isDead()) {
            startFighting();
        } else {
            m_state = Waiting;
            m_animationFrameIndex = 0;
            m_moveTimer->stop();
        }

        return;
    }

    if (distance <= 0.001) {
        return;
    }

    QPointF nextPos(
        current.x() + dx / distance * m_speed,
        current.y() + dy / distance * m_speed
        );

    setScenePosition(nextPos);
}

//进入战斗状态：阻挡敌人，启动双方攻击节奏，并通知敌人播放攻击动画
void BarrackSoldier::startFighting()
{
    if (m_targetEnemy.isNull() || m_targetEnemy->isDead()) {
        finishFightAndReturnHome();
        return;
    }

    m_state = Fighting;
    m_animationFrameIndex = 0;
    m_isAttackSwinging = false;
    m_hasDealtDamageThisSwing = false;
    m_moveTimer->stop();

    if (!m_isFightSoundPlaying) {
        SoundManager::startSoldiersFighting();
        m_isFightSoundPlaying = true;
    }

    if (!m_isBlockingTarget) {
        m_targetEnemy->addBlocker();
        m_isBlockingTarget = true;
    }

    //统一走BaseEnemy接口
    m_targetEnemy->startAttackAnimation(scenePos());

    //士兵攻击
    if (!m_attackTimer->isActive()) {
        m_attackTimer->start(m_attackIntervalMs);
    }

    //敌人攻击士兵
    if (!m_enemyAttackTimer->isActive()) {
        m_enemyAttackTimer->start(m_targetEnemy->attackIntervalMs());
    }

    //进入战斗后先立刻挥第一刀，但真正伤害会在动画命中帧结算
    startAttackSwing();
}

//按攻击间隔启动一次挥刀动作，不直接造成伤害
void BarrackSoldier::startAttackSwing()
{
    if (m_state != Fighting) {
        return;
    }

    if (m_targetEnemy.isNull() || m_targetEnemy->isDead()) {
        finishFightAndReturnHome();
        return;
    }

    //上一次挥刀还没播完，不重复启动
    if (m_isAttackSwinging) {
        return;
    }

    m_isAttackSwinging = true;
    m_hasDealtDamageThisSwing = false;
    m_animationFrameIndex = 0;
}

//攻击动画命中帧调用，真正对敌人造成一次伤害
void BarrackSoldier::dealAttackDamage()
{
    if (m_state != Fighting) {
        return;
    }

    if (m_targetEnemy.isNull() || m_targetEnemy->isDead()) {
        finishFightAndReturnHome();
        return;
    }

    m_targetEnemy->takeDamage(m_damage);

    if (m_targetEnemy.isNull() || m_targetEnemy->isDead()) {
        finishFightAndReturnHome();
        return;
    }
}

//敌人按自己的攻击间隔对士兵造成伤害
void BarrackSoldier::enemyAttackSoldier()
{
    if (m_state != Fighting) {
        return;
    }

    if (m_targetEnemy.isNull() || m_targetEnemy->isDead()) {
        finishFightAndReturnHome();
        return;
    }

    takeDamage(m_targetEnemy->attackDamage());
}


//释放当前敌人，解除阻挡，并停止双方攻击计时器
void BarrackSoldier::releaseTarget()
{
    if (m_isFightSoundPlaying) {
        SoundManager::stopSoldiersFighting();
        m_isFightSoundPlaying = false;
    }

    if (!m_targetEnemy.isNull()) {
        m_targetEnemy->stopAttackAnimation();
    }

    if (!m_targetEnemy.isNull() && m_isBlockingTarget) {
        m_targetEnemy->removeBlocker();
    }

    m_isBlockingTarget = false;
    m_targetEnemy.clear();

    m_isAttackSwinging = false;
    m_hasDealtDamageThisSwing = false;

    if (m_attackTimer) {
        m_attackTimer->stop();
    }

    if (m_enemyAttackTimer) {
        m_enemyAttackTimer->stop();
    }
}

//士兵受到伤害，血量归零后播放死亡动画
void BarrackSoldier::takeDamage(int damage)
{
    if (m_state == Dead) {
        return;
    }

    m_hp -= damage;

    if (m_hp < 0) {
        m_hp = 0;
    }

    updateHpBar();

    if (m_hp > 0) {
        return;
    }

    m_state = Dead;
    m_animationFrameIndex = 0;
    m_isAttackSwinging = false;
    m_hasDealtDamageThisSwing = false;

    releaseTarget();

    if (m_moveTimer) {
        m_moveTimer->stop();
    }

    if (m_attackTimer) {
        m_attackTimer->stop();
    }

    if (m_enemyAttackTimer) {
        m_enemyAttackTimer->stop();
    }

    if (m_hpBarBackground) {
        m_hpBarBackground->hide();
    }

    if (m_hpBar) {
        m_hpBar->hide();
    }
}

//士兵复活后从兵营门口重新走回集结点
void BarrackSoldier::revive(const QPointF &scenePos)
{
    m_hp = m_maxHp;
    m_state = Waiting;
    m_animationFrameIndex = 0;
    m_isAttackSwinging = false;
    m_hasDealtDamageThisSwing = false;

    releaseTarget();

    setScenePosition(scenePos);
    show();
    setEnabled(true);

    if (m_hpBarBackground) {
        m_hpBarBackground->show();
    }

    if (m_hpBar) {
        m_hpBar->show();
    }

    updateHpBar();

    moveToHome();
}

//根据当前状态返回应该播放的动画帧列表
const QVector<QPixmap> &BarrackSoldier::currentAnimationFrames() const
{
    if (m_state == Dead) {
        return m_deathFrames;
    }

    if (m_state == Fighting) {
        return m_facingLeft ? m_attackLeftFrames : m_attackRightFrames;
    }

    if (m_state == Moving) {
        return m_facingLeft ? m_walkLeftFrames : m_walkRightFrames;
    }

    return m_idleFrames;
}

//刷新士兵血条宽度
void BarrackSoldier::updateHpBar()
{
    if (!m_hpBar || m_maxHp <= 0) {
        return;
    }

    qreal hpPercent = static_cast<qreal>(m_hp) / m_maxHp;

    if (hpPercent < 0.0) {
        hpPercent = 0.0;
    }

    if (hpPercent > 1.0) {
        hpPercent = 1.0;
    }

    m_hpBar->setRect(-16, -20, 32 * hpPercent, 4);
}

//战斗结束后清理目标，并让士兵返回集结点
void BarrackSoldier::finishFightAndReturnHome()
{
    releaseTarget();

    if (m_state == Dead) {
        return;
    }

    m_state = Waiting;
    m_animationFrameIndex = 0;
    m_isAttackSwinging = false;
    m_hasDealtDamageThisSwing = false;

    moveToHome();
}


//根据x方向移动量决定士兵朝向
void BarrackSoldier::setFacingByDelta(qreal dx)
{
    if (qAbs(dx) < 0.1) {
        return;
    }

    m_facingLeft = dx < 0;
}

//每隔一段时间刷新士兵当前动画帧
void BarrackSoldier::updateAnimation()
{
    //没有挥刀时不循环攻击帧；只有startAttackSwing()后才播放一次攻击动画。
    if (m_state == Fighting) {
        const QVector<QPixmap> &attackFrames =
            m_facingLeft ? m_attackLeftFrames : m_attackRightFrames;

        const QVector<QPixmap> &idleFrames =
            m_facingLeft ? m_idleLeftFrames : m_idleFrames;

        if (attackFrames.isEmpty()) {
            return;
        }

        //两次攻击之间普通站立帧
        if (!m_isAttackSwinging) {
            if (!idleFrames.isEmpty()) {
                setPixmap(idleFrames.first());
                setOffset(-pixmap().width() / 2.0, -pixmap().height() / 2.0);
            }

            return;
        }

        if (m_animationFrameIndex >= m_attackFrameSequence.size()) {
            m_isAttackSwinging = false;
            m_hasDealtDamageThisSwing = false;
            m_animationFrameIndex = 0;
            return;
        }

        int realFrameIndex = m_attackFrameSequence[m_animationFrameIndex];

        if (realFrameIndex >= attackFrames.size()) {
            realFrameIndex = attackFrames.size() - 1;
        }

        setPixmap(attackFrames[realFrameIndex]);
        setOffset(-pixmap().width() / 2.0, -pixmap().height() / 2.0);

        //播到命中帧时，只造成一次伤害
        if (realFrameIndex == m_attackHitFrame &&
            !m_hasDealtDamageThisSwing) {
            m_hasDealtDamageThisSwing = true;
            dealAttackDamage();

            if (m_state != Fighting) {
                return;
            }
        }

        ++m_animationFrameIndex;

        if (m_animationFrameIndex >= m_attackFrameSequence.size()) {
            m_isAttackSwinging = false;
            m_hasDealtDamageThisSwing = false;
            m_animationFrameIndex = 0;
        }

        return;
    }
    const QVector<QPixmap> &frames = currentAnimationFrames();

    if (frames.isEmpty()) {
        return;
    }

    if (m_animationFrameIndex >= frames.size()) {
        if (m_state == Dead) {
            hide();
            setEnabled(false);
            m_animationFrameIndex = frames.size() - 1;
            return;
        }

        m_animationFrameIndex = 0;
    }

    setPixmap(frames[m_animationFrameIndex]);
    setOffset(-pixmap().width() / 2.0, -pixmap().height() / 2.0);

    ++m_animationFrameIndex;
}

bool BarrackSoldier::isAvailable() const
{
    return m_state == Waiting;
}

bool BarrackSoldier::isDead() const
{
    return m_state == Dead;
}

bool BarrackSoldier::isFighting() const
{
    return m_state == Fighting;
}
