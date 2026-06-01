#ifndef BOMB_H
#define BOMB_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QTimer>
#include <QPointF>

class Bomb : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT

public:
    explicit Bomb(QGraphicsItem *parent = nullptr);
    ~Bomb() override;

    void setDamage(int damage);
    void setExplosionRadius(qreal radius);
    void setTargetPoint(const QPointF &targetPoint);
    void startMove();

private slots:
    void moveToTarget();

private:
    void explode();
    void destroySelf();

private:
    int m_damage;
    qreal m_explosionRadius;

    QPointF m_targetPoint;
    QPointF m_startPoint;

    int m_elapsedMs;
    int m_flightDurationMs;
    qreal m_arcHeight;

    QTimer *m_moveTimer;
    bool m_destroying;

};

#endif // BOMB_H
