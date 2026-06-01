#ifndef MAGE_TOWER_LV1_H
#define MAGE_TOWER_LV1_H

#include "base_tower.h"

#include <QGraphicsPixmapItem>
#include <QVector>
#include <QPixmap>
#include <QTimer>

class BaseEnemy;

class MageTowerLv1 : public BaseTower
{
    Q_OBJECT

public:
    explicit MageTowerLv1(QGraphicsItem *parent = nullptr);
    ~MageTowerLv1() override;

protected:
    //法师塔建造
    QPixmap buildPixmap() const override;

    //建造完成后创建法师,播放音效
    void onBuildFinished() override;

    //法师塔攻击
    void attackEnemy(BaseEnemy *enemy) override;

private slots:
    //更新法师施法动画
    void updateShooterAnimation();

    //更新塔身闪光动画
    void updateShineAnimation();

private:
    //初始化一级法师塔基础数值和图片
    void initTower();

    //创建法师
    void createShooter();

    //加载法师塔动画帧
    void loadMageFrames();

    //播放法师施法动画
    void playShooterAnimation(const QVector<QPixmap> &frames);

    //播放塔身闪光动画
    void playShineAnimation();

    //裁剪一帧
    QPixmap towerFrame(int x, int y, int w, int h, bool rotated) const;

private:
    QGraphicsPixmapItem *m_shooter;

    QVector<QPixmap> m_shootUpFrames;
    QVector<QPixmap> m_shootDownFrames;
    QVector<QPixmap> m_shineFrames;

    QTimer *m_shooterAnimTimer;
    QTimer *m_shineTimer;

    QVector<QPixmap> m_currentShooterFrames;
    int m_shooterFrameIndex;
    int m_shineFrameIndex;
};

#endif // MAGE_TOWER_LV1_H
