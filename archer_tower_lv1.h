#ifndef ARCHER_TOWER_LV1_H
#define ARCHER_TOWER_LV1_H

#include "base_tower.h"

#include <QGraphicsPixmapItem>
#include <QVector>
#include <QPixmap>
#include <QTimer>

class BaseEnemy;

class ArcherTowerLv1 : public BaseTower
{
    Q_OBJECT

public:
    explicit ArcherTowerLv1(QGraphicsItem *parent = nullptr);
    ~ArcherTowerLv1() override;

protected:
    //建造完成后创建两个弓箭手
    void onBuildFinished() override;

    //箭塔的具体攻击方式：播放弓箭手动画并生成 Arrow
    void attackEnemy(BaseEnemy *enemy) override;

private slots:
    //更新当前弓箭手的射击动画帧
    void updateShooterAnimation();

private:
    //初始化一级箭塔的图片和基础数值
    void initTower();

    //创建两个弓箭手图元
    void createShooters();

    //加载一级弓箭手的射击动画帧
    void loadShooterFrames();

    //播放指定弓箭手的射击动画
    void playShooterAnimation(QGraphicsPixmapItem *shooter,
                              const QVector<QPixmap> &frames,
                              bool flipX);

    //从 towers-hd.png 里裁剪一帧，并处理 plist 里的旋转帧
    QPixmap towerFrame(int x, int y, int w, int h, bool rotated) const;

private:
    QGraphicsPixmapItem *m_shooter1;
    QGraphicsPixmapItem *m_shooter2;

    QVector<QPixmap> m_shootDownFrames;
    QVector<QPixmap> m_shootTopFrames;

    QTimer *m_shooterAnimTimer;
    QGraphicsPixmapItem *m_currentShooter;
    QVector<QPixmap> m_currentShooterFrames;

    int m_shooterFrameIndex;
    int m_shootTag;
    bool m_currentFlipX;
};

#endif // ARCHER_TOWER_LV1_H
