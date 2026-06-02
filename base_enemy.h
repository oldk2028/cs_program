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
    void setPaused(bool paused);

    void setPath(const QVector<QPointF> &path);
    void addBlocker();
    void removeBlocker();
    bool isBlocked() const;
    virtual void startAttackAnimation(const QPointF &targetScenePos);
    virtual void stopAttackAnimation();
    virtual int attackDamage() const;
    virtual int attackIntervalMs() const;

signals:
    void reachedGoal(BaseEnemy *enemy);
    void killed(BaseEnemy *enemy);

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
    void finishPath();
};

#endif // BASE_ENEMY_H
