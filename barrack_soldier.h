#ifndef BARRACK_SOLDIER_H
#define BARRACK_SOLDIER_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QTimer>
#include <QPointer>
#include <QPointF>
#include <QVector>
#include <QGraphicsRectItem>

class BaseEnemy;

class BarrackSoldier : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT

public:
    // 士兵状态：待机、移动、战斗、死亡
    enum SoldierState {
        Waiting,
        Moving,
        Fighting,
        Dead
    };

public:
    explicit BarrackSoldier(QGraphicsItem *parent = nullptr);
    ~BarrackSoldier() override;

    //设置士兵的集结点站位
    void setHomeScenePos(const QPointF &scenePos);

    //把坐标转换成当前父图元坐标并设置位置
    void setScenePosition(const QPointF &scenePos);

    //移动回自己的集结点站位
    void moveToHome();

    //移动到指定 scene 坐标
    void moveToScenePoint(const QPointF &scenePos);

    //前往敌人位置，接触后进入战斗状态
    void interceptEnemy(BaseEnemy *enemy);

    //士兵受到伤害，血量归零后播放死亡动画
    void takeDamage(int damage);

    //士兵复活并从兵营门口重新走向集结点
    void revive(const QPointF &scenePos);

    bool isAvailable() const;
    bool isDead() const;
    bool isFighting() const;

private slots:
    //更新士兵移动位置
    void updateMove();

    //按攻击间隔启动一次挥刀动作
    void startAttackSwing();

    //敌人按自己的攻击间隔对士兵造成伤害
    void enemyAttackSoldier();

    //根据当前状态更新移动攻击死亡动画帧
    void updateAnimation();

private:
    //进入近战状态，并阻挡目标敌人
    void startFighting();

    //释放当前敌人，解除阻挡关系
    void releaseTarget();

    // 战斗结束后清理目标，并让士兵返回集结点
    void finishFightAndReturnHome();

    //攻击动画命中帧调用，真正对敌人造成一次伤害
    void dealAttackDamage();

    //刷新士兵血条显示
    void updateHpBar();

    //加载正式动画帧
    void loadFrames();

    //裁剪并还原一帧士兵图片
    QPixmap soldierFrame(int x, int y, int w, int h,
                         bool rotated,
                         int sourceW, int sourceH,
                         int drawX, int drawY,
                         int drawW, int drawH) const;

    //根据当前状态切换使用哪组动画
    const QVector<QPixmap> &currentAnimationFrames() const;

    //设置士兵朝向，向左时使用镜像帧
    void setFacingByDelta(qreal dx);

private:
    int m_hp;
    int m_maxHp;
    int m_damage;
    qreal m_speed;

    SoldierState m_state;

    QPointF m_homeScenePos;
    QPointF m_destinationScenePos;

    QPointer<BaseEnemy> m_targetEnemy;

    QTimer *m_moveTimer;
    QTimer *m_attackTimer;
    QTimer *m_enemyAttackTimer;
    QTimer *m_animationTimer;

    bool m_isBlockingTarget;
    bool m_facingLeft;

    bool m_isAttackSwinging;
    bool m_hasDealtDamageThisSwing;

    bool m_isFightSoundPlaying;

    int m_attackHitFrame;
    int m_attackIntervalMs;

    QGraphicsRectItem *m_hpBarBackground;
    QGraphicsRectItem *m_hpBar;

    int m_animationFrameIndex;

    QPixmap m_spriteSheet;

    QVector<QPixmap> m_idleLeftFrames;
    QVector<QPixmap> m_idleFrames;
    QVector<QPixmap> m_walkRightFrames;
    QVector<QPixmap> m_walkLeftFrames;
    QVector<QPixmap> m_attackRightFrames;
    QVector<QPixmap> m_attackLeftFrames;
    QVector<QPixmap> m_deathFrames;

    QVector<int> m_attackFrameSequence;
};

#endif // BARRACK_SOLDIER_H
