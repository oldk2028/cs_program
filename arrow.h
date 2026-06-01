#ifndef ARROW_H
#define ARROW_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QTimer>
#include <QPointer>

class BaseEnemy;

class Arrow : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT

public:
    explicit Arrow(QGraphicsItem *parent = nullptr);
    ~Arrow() override;

    void setDamage(int damage);
    int damage() const;

    void setTarget(BaseEnemy *target); // 设置箭头要追踪的敌人
    void startMove();

private slots:
    void moveToTarget();
    void destroySelf();

private:
    int m_damage;
    qreal m_speed;
    QPointer<BaseEnemy> m_target;
    QTimer *m_moveTimer;
    bool m_destroying;
};

#endif // ARROW_H
