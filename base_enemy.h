#ifndef BASE_ENEMY_H
#define BASE_ENEMY_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QGraphicsRectItem>
#include <QTimer>
#include <QVector>
#include <QPointF>
#include <QPixmap>

class BaseEnemy : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT

public:
    explicit BaseEnemy(QGraphicsItem *parent = nullptr);
    ~BaseEnemy() override;

    QPointF centerPos() const;

    void takeDamage(int damage);
    bool isDead() const;

    void setPath(const QVector<QPointF> &path);

    void addBlocker();
    void removeBlocker();
    bool isBlocked() const;
    //以下虚函数涉及兵营索敌等拦截系统
    //敌人进入近战攻击状态，士兵拦截成功时调用
    virtual void startAttackAnimation(const QPointF &targetScenePos);

    //敌人离开近战攻击状态，士兵死亡或敌人死亡时调用
    virtual void stopAttackAnimation();

    //敌人的近战伤害，士兵被拦截时会按这个数值扣血
    virtual int attackDamage() const;

    //敌人的攻击间隔，单位 ms
    virtual int attackIntervalMs() const;

protected:
    enum Direction {
        MoveRight,
        MoveLeft,
        MoveUp,
        MoveDown
    };

protected:
    void setStats(int hp, int armor, qreal speed);
    void startMoving(int intervalMs = 30);

    QPixmap cropFrame(int x, int y, int w, int h) const;
    void setInitialFrame(const QPixmap &pixmap);

    virtual void loadFrames() = 0;

protected:
    QPixmap m_spriteSheet;

    QVector<QPixmap> m_rightFrames;
    QVector<QPixmap> m_leftFrames;
    QVector<QPixmap> m_upFrames;
    QVector<QPixmap> m_downFrames;
    QVector<QPixmap> m_deathFrames;

private slots:
    void updateEnemy();

private:
    int m_hp;
    int m_maxHp;
    int m_armor;
    bool m_isDead;
    int m_blockerCount;

    QTimer *m_moveTimer;

    QGraphicsRectItem *m_hpBarBackground;
    QGraphicsRectItem *m_hpBar;

    QVector<QPointF> m_path;
    int m_pathIndex;
    qreal m_speed;

    Direction m_direction;

    int m_frameIndex;
    int m_frameTick;

    int m_deathFrameIndex;
    int m_deathFrameTick;
    bool m_pendingDelete;

private:
    void moveAlongPath();
    void updateAnimation();
    void updateDeathAnimation();
    void updateHpBar();
    void die();
    void finishDeath();
};

#endif // BASE_ENEMY_H
