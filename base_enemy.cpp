#include "base_enemy.h"

#include <QBrush>
#include <QGraphicsScene>
#include <QtMath>

BaseEnemy::BaseEnemy(QGraphicsItem *parent)
    : QObject(),
    QGraphicsPixmapItem(parent),
    m_hp(1),
    m_maxHp(1),
    m_armor(0),
    m_isDead(false),
    m_blockerCount(0),
    m_moveTimer(new QTimer(this)),
    m_hpBarBackground(nullptr),
    m_hpBar(nullptr),
    m_pathIndex(0),
    m_speed(0),
    m_direction(MoveRight),
    m_frameIndex(0),
    m_frameTick(0),
    m_deathFrameIndex(0),
    m_deathFrameTick(0),
    m_pendingDelete(false)
{
    // 血条背景
    m_hpBarBackground = new QGraphicsRectItem(this);
    m_hpBarBackground->setRect(-20, -32, 40, 5);
    m_hpBarBackground->setBrush(QBrush(Qt::darkGray));
    m_hpBarBackground->setPen(Qt::NoPen);

    // 血条本体
    m_hpBar = new QGraphicsRectItem(this);
    m_hpBar->setRect(-20, -32, 40, 5);
    m_hpBar->setBrush(QBrush(Qt::green));
    m_hpBar->setPen(Qt::NoPen);

    connect(m_moveTimer, &QTimer::timeout, this, &BaseEnemy::updateEnemy);
}

BaseEnemy::~BaseEnemy()
{
    if (m_moveTimer) {
        m_moveTimer->stop();
        m_moveTimer->disconnect();
    }
}

void BaseEnemy::setStats(int hp, int armor, qreal speed)
{
    m_hp = hp;
    m_maxHp = hp;
    m_armor = armor;
    m_speed = speed;

    updateHpBar();
}

void BaseEnemy::startMoving(int intervalMs)
{
    if (m_moveTimer && !m_moveTimer->isActive()) {
        m_moveTimer->start(intervalMs);
    }
}

void BaseEnemy::setInitialFrame(const QPixmap &pixmap)
{
    if (pixmap.isNull()) {
        return;
    }

    setPixmap(pixmap);
    setOffset(-pixmap.width() / 2.0, -pixmap.height() / 2.0);
}

QPixmap BaseEnemy::cropFrame(int x, int y, int w, int h) const
{
    if (m_spriteSheet.isNull()) {
        return QPixmap();
    }

    QPixmap frame = m_spriteSheet.copy(x, y, w, h);
    return frame.scaled(w, h, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
}

void BaseEnemy::setPath(const QVector<QPointF> &path)
{
    m_path = path;

    if (!m_path.isEmpty()) {
        setPos(m_path.first());
    }

    // 当前已经在第 0 个点，所以下一个目标应该是第 1 个点
    m_pathIndex = (m_path.size() > 1) ? 1 : 0;
}

QPointF BaseEnemy::centerPos() const
{
    // 由于已经设置 setOffset(-w/2, -h/2)，scenePos 就接近身体中心
    return scenePos();
}

void BaseEnemy::updateEnemy()
{
    if (m_pendingDelete) {
        return;
    }

    if (m_isDead) {
        updateDeathAnimation();
        return;
    }

    if (m_blockerCount > 0) {
        return;
    }

    moveAlongPath();
    updateAnimation();
}

void BaseEnemy::moveAlongPath()
{
    if (m_path.size() < 2) {
        return;
    }

    QPointF target = m_path[m_pathIndex];
    QPointF current = pos();

    qreal dx = target.x() - current.x();
    qreal dy = target.y() - current.y();
    qreal distance = qSqrt(dx * dx + dy * dy);

    if (distance <= m_speed) {
        setPos(target);

        m_pathIndex++;
        if (m_pathIndex >= m_path.size()) {
            finishPath();
            return;
        }

        QPointF nextTarget = m_path[m_pathIndex];
        qreal nextDx = nextTarget.x() - pos().x();
        qreal nextDy = nextTarget.y() - pos().y();

        if (qAbs(nextDx) >= qAbs(nextDy)) {
            m_direction = nextDx >= 0 ? MoveRight : MoveLeft;
        } else {
            m_direction = nextDy >= 0 ? MoveDown : MoveUp;
        }

        return;
    }

    if (qAbs(dx) >= qAbs(dy)) {
        m_direction = dx >= 0 ? MoveRight : MoveLeft;
    } else {
        m_direction = dy >= 0 ? MoveDown : MoveUp;
    }

    setPos(current.x() + dx / distance * m_speed,
           current.y() + dy / distance * m_speed);
}

void BaseEnemy::updateAnimation()
{
    m_frameTick++;

    if (m_frameTick < 3) {
        return;
    }

    m_frameTick = 0;
    m_frameIndex++;

    const QVector<QPixmap> *frames = &m_rightFrames;

    switch (m_direction) {
    case MoveRight:
        frames = &m_rightFrames;
        break;
    case MoveLeft:
        frames = &m_leftFrames;
        break;
    case MoveUp:
        frames = &m_upFrames;
        break;
    case MoveDown:
        frames = &m_downFrames;
        break;
    }

    if (frames->isEmpty()) {
        return;
    }

    m_frameIndex %= frames->size();

    setPixmap(frames->at(m_frameIndex));
    setOffset(-pixmap().width() / 2.0, -pixmap().height() / 2.0);
}

void BaseEnemy::takeDamage(int damage)
{
    if (m_isDead) {
        return;
    }

    int realDamage = damage - m_armor;

    if (realDamage < 1) {
        realDamage = 1;
    }

    m_hp -= realDamage;

    if (m_hp <= 0) {
        m_hp = 0;
        updateHpBar();
        die();
        return;
    }

    updateHpBar();
}

void BaseEnemy::updateHpBar()
{
    if (!m_hpBar || m_maxHp <= 0) {
        return;
    }

    qreal hpPercent = static_cast<qreal>(m_hp) / m_maxHp;
    m_hpBar->setRect(-20, -32, 40 * hpPercent, 5);
}

void BaseEnemy::die()
{
    if (m_isDead) {
        return;
    }

    m_isDead = true;
    m_deathFrameIndex = 0;
    m_deathFrameTick = 0;
    m_blockerCount = 0;

    emit killed(this);

    if (m_hpBarBackground) {
        m_hpBarBackground->hide();
    }

    if (m_hpBar) {
        m_hpBar->hide();
    }

    if (!m_deathFrames.isEmpty()) {
        setPixmap(m_deathFrames.first());
        setOffset(-pixmap().width() / 2.0, -pixmap().height() / 2.0);
    }
}

void BaseEnemy::updateDeathAnimation()
{
    if (m_deathFrames.isEmpty()) {
        finishDeath();
        return;
    }

    m_deathFrameTick++;

    if (m_deathFrameTick < 4) {
        return;
    }

    m_deathFrameTick = 0;
    m_deathFrameIndex++;

    if (m_deathFrameIndex >= m_deathFrames.size()) {
        finishDeath();
        return;
    }

    setPixmap(m_deathFrames.at(m_deathFrameIndex));
    setOffset(-pixmap().width() / 2.0, -pixmap().height() / 2.0);
}

void BaseEnemy::finishDeath()
{
    if (m_pendingDelete) {
        return;
    }

    m_pendingDelete = true;

    if (m_moveTimer) {
        m_moveTimer->stop();
    }

    setVisible(false);
    setEnabled(false);

    // 这里先不要 removeItem / deleteLater。
    // 等 Arrow / Tower 全部切换到 BaseEnemy + QPointer 后，再统一做敌人清理。
}

bool BaseEnemy::isDead() const
{
    return m_isDead;
}

void BaseEnemy::addBlocker()
{
    if (!m_isDead) {
        ++m_blockerCount;
    }
}

void BaseEnemy::removeBlocker()
{
    if (m_blockerCount > 0) {
        --m_blockerCount;
    }
}

bool BaseEnemy::isBlocked() const
{
    return m_blockerCount > 0;
}

void BaseEnemy::startAttackAnimation(const QPointF &targetScenePos)
{
    Q_UNUSED(targetScenePos);
}

void BaseEnemy::stopAttackAnimation()
{
}

int BaseEnemy::attackDamage() const
{
    return 3;
}

int BaseEnemy::attackIntervalMs() const
{
    return 1200;
}

void BaseEnemy::setPaused(bool paused)
{
    if (!m_moveTimer) {
        return;
    }

    if (paused) {
        m_moveTimer->stop();
    } else if (!m_pendingDelete) {
        m_moveTimer->start(30);
    }
}

void BaseEnemy::finishPath()
{
    if (m_pendingDelete) {
        return;
    }

    m_pendingDelete = true;

    if (m_moveTimer) {
        m_moveTimer->stop();
    }

    emit reachedGoal(this);

    setVisible(false);
    setEnabled(false);

    if (scene()) {
        scene()->removeItem(this);
    }

    deleteLater();
}
