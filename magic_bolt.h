#ifndef MAGIC_BOLT_H
#define MAGIC_BOLT_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QPointer>
#include <QTimer>
#include <QVector>
#include <QPixmap>

class BaseEnemy;

class MagicBolt : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT

public:
    explicit MagicBolt(QGraphicsItem *parent = nullptr);
    ~MagicBolt() override;

    //魔法弹伤害
    void setDamage(int damage);

    //魔法弹追踪目标
    void setTarget(BaseEnemy *target);

    // 开始飞行
    void startMove();

private slots:
    //每帧向目标移动
    void moveToTarget();

    //更新魔法弹自身动画帧
    void updateAnimation();

private:
    //裁剪魔法弹帧
    QPixmap loadBoltFrame(int x, int y, int w, int h, bool rotated) const;

    //命中或目标失效后销毁自身
    void destroySelf();

private:
    int m_damage;
    qreal m_speed;

    QPointer<BaseEnemy> m_target;

    QTimer *m_moveTimer;
    QTimer *m_animTimer;

    QVector<QPixmap> m_frames;
    int m_frameIndex;

    bool m_destroying;
};

#endif // MAGIC_BOLT_H
