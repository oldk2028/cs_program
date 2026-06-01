#ifndef ARTILLERY_TOWER_LV1_H
#define ARTILLERY_TOWER_LV1_H

#include "base_tower.h"

class BaseEnemy;

class ArtilleryTowerLv1 : public BaseTower
{
    Q_OBJECT

public:
    explicit ArtilleryTowerLv1(QGraphicsItem *parent = nullptr);
    //炮塔销毁前停止自己的动画计时器
    ~ArtilleryTowerLv1() override;


protected:
    //炮塔建造完成后播放音效
    void onBuildFinished() override;

    //炮塔攻击方式
    void attackEnemy(BaseEnemy *enemy) override;

private:
    QTimer *m_animationTimer;
    int m_animationFrame;
    //当前是否正在播放攻击动画
    bool m_isAttackAnimating;

    void startAttackAnimation();
    void updateAttackAnimation();
    //使用这个函数来交换七个图集的动画帧
    QPixmap artilleryPixmap(int frameIndex) const;

};

#endif // ARTILLERY_TOWER_LV1_H
