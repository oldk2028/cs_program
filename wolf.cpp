#include "wolf.h"

#include <QDebug>
#include <QResource>
#include <QTransform>

//初始化 Wolf 数值、移动帧和攻击动画计时器
Wolf::Wolf(QGraphicsItem *parent)
    : BaseEnemy(parent),
    m_attackAnimationTimer(new QTimer(this)),
    m_attackFrameIndex(0),
    m_attackFacingLeft(false)
{
    setStats(35, 0, 3.0);

    loadFrames();

    if (!m_rightFrames.isEmpty()) {
        setInitialFrame(m_rightFrames.first());
    }

    connect(m_attackAnimationTimer, &QTimer::timeout,
            this, &Wolf::updateAttackAnimation);

    startMoving(30);
}

//销毁前停止攻击动画计时器
Wolf::~Wolf()
{
    if (m_attackAnimationTimer) {
        m_attackAnimationTimer->stop();
        m_attackAnimationTimer->disconnect();
    }
}


void Wolf::loadFrames()
{
    const QString sheetPath = ":/assets/enemies_desert-hd.png";

    QResource wolfResource(sheetPath);
    qDebug() << "Wolf resource valid:" << wolfResource.isValid();

    m_spriteSheet = QPixmap(sheetPath);

    if (m_spriteSheet.isNull()) {
        qDebug() << "Failed to load" << sheetPath;
        return;
    }

    qDebug() << "Wolf sheet loaded:" << m_spriteSheet.size();

    //右方向跑动帧
    m_rightFrames = {
        wolfFrame(90, 806, 40, 30),
        wolfFrame(878, 602, 42, 34),
        wolfFrame(518, 448, 40, 36),
        wolfFrame(530, 638, 42, 34),
        wolfFrame(414, 708, 38, 32),
        wolfFrame(920, 708, 36, 30),
        wolfFrame(926, 806, 36, 28),
        wolfFrame(990, 318, 34, 28),
        wolfFrame(528, 838, 34, 28)
    };

    //左方向先直接镜像右方向
    for (const QPixmap &frame : m_rightFrames) {
        m_leftFrames.push_back(frame.transformed(QTransform().scale(-1, 1)));
    }

    //目前先用右方向帧代替向下
    m_downFrames = m_rightFrames;

    //向上帧
    m_upFrames = {
        wolfFrame(204, 774, 30, 30),
        wolfFrame(204, 774, 30, 30),
        wolfFrame(454, 708, 30, 32),
        wolfFrame(454, 708, 30, 32),
        wolfFrame(748, 708, 30, 32),
        wolfFrame(748, 708, 30, 32),
        wolfFrame(968, 774, 30, 30),
        wolfFrame(968, 774, 30, 30),
        wolfFrame(118, 868, 30, 26),
        wolfFrame(118, 868, 30, 26),
        wolfFrame(302, 896, 30, 26),
        wolfFrame(302, 896, 30, 26),
        wolfFrame(420, 838, 30, 28),
        wolfFrame(420, 838, 30, 28),
        wolfFrame(670, 638, 30, 32),
        wolfFrame(670, 638, 30, 32),
        wolfFrame(552, 674, 30, 32),
        wolfFrame(552, 674, 30, 32),
        wolfFrame(88, 838, 30, 28),
        wolfFrame(88, 838, 30, 28)
    };

    // 死亡帧
    m_deathFrames = {
        wolfFrame(364, 896, 22, 24),
        wolfFrame(448, 406, 42, 38),
        wolfFrame(746, 114, 54, 50),
        wolfFrame(278, 114, 58, 54),
        wolfFrame(358, 0, 60, 58),
        wolfFrame(894, 0, 60, 56),
        wolfFrame(834, 0, 58, 56),
        wolfFrame(182, 114, 50, 54),
        wolfFrame(752, 806, 28, 28)
    };
    //攻击帧
    m_attackRightFrames = {
        wolfFrame(854, 806, 42, 28),
        wolfFrame(254, 838, 42, 28),
        wolfFrame(980, 526, 44, 28),
        wolfFrame(374, 838, 44, 28),
        wolfFrame(980, 674, 44, 30),
        wolfFrame(206, 742, 44, 30),
        wolfFrame(214, 806, 42, 28),
        wolfFrame(484, 838, 42, 28),
        wolfFrame(706, 806, 44, 28),
        wolfFrame(400, 806, 42, 28)
    };

    for (const QPixmap &frame : m_attackRightFrames) {
        m_attackLeftFrames.push_back(frame.transformed(QTransform().scale(-1, 1)));
    }

}

//士兵拦截后调用，根据士兵位置决定朝向
void Wolf::startAttackAnimation(const QPointF &targetScenePos)
{
    if (isDead()) {
        return;
    }

    m_attackFacingLeft = targetScenePos.x() < scenePos().x();

    //如果已经在播放攻击动画，不要每次重复重置
    if (m_attackAnimationTimer && m_attackAnimationTimer->isActive()) {
        return;
    }

    m_attackFrameIndex = 0;

    if (m_attackAnimationTimer) {
        m_attackAnimationTimer->start(90);
    }
}

//停止攻击动画，回到当前方向的普通移动帧
void Wolf::stopAttackAnimation()
{
    if (m_attackAnimationTimer) {
        m_attackAnimationTimer->stop();
    }

    m_attackFrameIndex = 0;

    if (!isDead() && !m_rightFrames.isEmpty()) {
        setPixmap(m_attackFacingLeft ? m_leftFrames.first() : m_rightFrames.first());
    }
}

//被阻挡时循环播放近战攻击帧
void Wolf::updateAttackAnimation()
{
    if (isDead()) {
        stopAttackAnimation();
        return;
    }

    const QVector<QPixmap> &frames =
        m_attackFacingLeft ? m_attackLeftFrames : m_attackRightFrames;

    if (frames.isEmpty()) {
        return;
    }

    if (m_attackFrameIndex >= frames.size()) {
        m_attackFrameIndex = 0;
    }

    setPixmap(frames[m_attackFrameIndex]);
    setOffset(-pixmap().width() / 2.0, -pixmap().height() / 2.0);

    ++m_attackFrameIndex;
}

QPixmap Wolf::wolfFrame(int x, int y, int w, int h) const
{
    return cropFrame(x, y, w, h);
}

//Wolf近战伤害
int Wolf::attackDamage() const
{
    return 4;
}

//Wolf近战攻击间隔
int Wolf::attackIntervalMs() const
{
    return 1200;
}
