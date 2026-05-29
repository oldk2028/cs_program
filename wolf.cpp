#include "wolf.h"

#include <QDebug>
#include <QResource>
#include <QTransform>

Wolf::Wolf(QGraphicsItem *parent)
    : BaseEnemy(parent)
{
    setStats(35, 0, 3.0);

    loadFrames();

    if (!m_rightFrames.isEmpty()) {
        setInitialFrame(m_rightFrames.first());
    }

    startMoving(30);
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

    // 右方向跑动帧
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

    // 左方向先直接镜像右方向
    for (const QPixmap &frame : m_rightFrames) {
        m_leftFrames.push_back(frame.transformed(QTransform().scale(-1, 1)));
    }

    // 目前先用右方向帧代替向下，后面如果你想更精细，再从 plist 里换真正 down 帧
    m_downFrames = m_rightFrames;

    // 向上帧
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
}

QPixmap Wolf::wolfFrame(int x, int y, int w, int h) const
{
    return cropFrame(x, y, w, h);
}
