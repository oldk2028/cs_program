#ifndef BARRACKS_TOWER_LV1_H
#define BARRACKS_TOWER_LV1_H

#include "base_tower.h"

#include <QVector>
#include <QPointF>
#include <QTimer>

class BarrackSoldier;
class BaseEnemy;

class BarracksTowerLv1 : public BaseTower
{
    Q_OBJECT

public:
    explicit BarracksTowerLv1(QGraphicsItem *parent = nullptr);
    ~BarracksTowerLv1() override;

    void updateTower() override;
    void showUpdateMenu() override;
    //拆除兵营
    void demolishTower() override;

    //设置兵营集结点，外部鼠标点击逻辑
    void setRallyPoint(const QPointF &scenePoint);

    //返回当前集结点，显示集结点位置
    QPointF rallyPoint() const;

protected:
    //周期性派空闲士兵去拦截敌人
    void attackEnemy(BaseEnemy *enemy) override;

    //建造完成后创建士兵，并启动补兵计时器
    void onBuildFinished() override;

private slots:
    //定期检查死亡士兵，一次补充一个
    void replenishSoldiers();

    //播放兵营门帘,出兵动画
    void updateDoorAnimation();

private:
    //初始化一级兵营数值、正式图片和建造动画
    void initTower();

    //建造完成后创建3个士兵
    void createSoldiers();

    //根据当前集结点刷新3个士兵的站位
    void updateSoldierHomePositions();

    //查找一个没有被其他士兵拦截的敌人
    BaseEnemy *findEnemyForSoldier() const;

    //查找一个空闲士兵
    BarrackSoldier *findAvailableSoldier() const;

    //根据门帘帧号合成一级兵营完整图片
    QPixmap barracksPixmap(int doorFrame) const;

    //播放一次兵营门帘动画，生成,补充士兵时调用
    void startDoorAnimation();

private:
    QVector<BarrackSoldier *> m_soldiers;
    QPointF m_rallyPoint;

    QTimer *m_replenishTimer;

    QTimer *m_doorTimer;
    QVector<int> m_doorFrameSequence;
    int m_doorFrameIndex;
};

#endif // BARRACKS_TOWER_LV1_H
