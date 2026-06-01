#ifndef WOLF_H
#define WOLF_H

#include "base_enemy.h"

#include <QVector>
#include <QPixmap>
#include <QTimer>
#include <QPointF>

class Wolf : public BaseEnemy
{
public:
    explicit Wolf(QGraphicsItem *parent = nullptr);
    ~Wolf() override;

    //士兵拦截时调用，播放近战攻击动画
    void startAttackAnimation(const QPointF &targetScenePos) override;

    //士兵离开、死亡或Wolf死亡时调用，停止攻击动画
    void stopAttackAnimation() override;

    //近战伤害
    int attackDamage() const override;

    //近战攻击间隔
    int attackIntervalMs() const override;


protected:
    //加载移动、死亡、攻击动画帧
    void loadFrames() override;

private:
    //裁剪单帧
    QPixmap wolfFrame(int x, int y, int w, int h) const;

    //攻击动画逐帧刷新
    void updateAttackAnimation();

private:
    QVector<QPixmap> m_attackRightFrames;
    QVector<QPixmap> m_attackLeftFrames;

    QTimer *m_attackAnimationTimer;
    int m_attackFrameIndex;
    bool m_attackFacingLeft;
};

#endif // WOLF_H
