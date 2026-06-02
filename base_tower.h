#ifndef BASE_TOWER_H
#define BASE_TOWER_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QTimer>
#include <QVector>
#include <QPixmap>
#include <QGraphicsSceneMouseEvent>

class BaseEnemy;

//塔的类型
enum TowerType
{
    ARCHER_1,
    ARCHER_2,
    ARCHER_3,

    MAGE_1,
    MAGE_2,
    MAGE_3,

    ARTILLERY_1,
    ARTILLERY_2,
    ARTILLERY_3,

    BARRACKS_1,
    BARRACKS_2,
    BARRACKS_3
};

class BaseTower : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT

public:
    explicit BaseTower(QGraphicsItem *parent = nullptr);
    ~BaseTower() override;

    TowerType towerType() const;
    int level() const;
    int force() const;
    qreal scope() const;
    int buildMoney() const;
    int updateMoney() const;
    qreal nextScope() const;
    bool isBuilt() const;
    void setPaused(bool paused);
    void setSelectedForGame(bool selected);
    void setBasePosition(const QPointF &scenePos);
    QPointF basePosition() const;

    //升级成下一等级塔
    virtual void updateTower();

    //点击塔时显示升级菜单
    virtual void showUpdateMenu();

    //兼容队友分支里的建造、升级、拆除接口
    virtual void buildTower();
    virtual void upgradeTower();
    virtual void demolishTower();

signals:
    void clicked(BaseTower *tower);

protected:
    //设置塔的基础数值，子类初始化时调用
    void setTowerStats(TowerType type,
                       int level,
                       int force,
                       qreal scope,
                       int buildMoney,
                       int updateMoney,
                       qreal nextScope,
                       int shootIntervalMs);

    //从 towers-hd.png 中裁剪一帧资源
    QPixmap loadTowerFrame(int x, int y, int w, int h, bool rotated) const;
    void alignToBasePosition();
    void stopTowerTimers();

    //返回建造中显示的图片，不同塔可以重写
    virtual QPixmap buildPixmap() const;

    //启动建造动画，建造完成后自动进入可攻击状态
    void startBuildAnimation();

    //在攻击范围内寻找最近的敌人
    BaseEnemy *findNearestEnemy() const;

    //建造完成后的钩子函数
    virtual void onBuildFinished();

    //找到敌人后，具体怎么攻击
    virtual void attackEnemy(BaseEnemy *enemy) = 0;
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

protected slots:
    //攻击计时器触发后调用，基类负责找敌人
    void shoot();

private slots:
    //更新建造进度条
    void updateBuildAnimation();

    //更新建造完成后的烟雾动画
    void updateBuildSmokeAnimation();

private:
    //建造进度满后，切回正式塔图片并启动攻击
    void finishBuildAnimation();

    //播放建造完成烟雾动画
    void playBuildSmokeAnimation();

    //让烟雾帧居中显示在塔身上
    void centerBuildSmokeItem();

protected:
    TowerType m_towerType;
    int m_level;
    int m_force;
    qreal m_scope;
    int m_buildMoney;
    int m_updateMoney;
    qreal m_nextScope;
    int m_shootIntervalMs;

    QTimer *m_shootTimer;
    QTimer *m_buildTimer;
    QTimer *m_smokeTimer;

    QGraphicsPixmapItem *m_buildBarBackground;
    QGraphicsPixmapItem *m_buildBar;
    QGraphicsPixmapItem *m_buildSmokeItem;

    QPixmap m_finalTowerPixmap;
    QPixmap m_buildBarFullPixmap;
    QVector<QPixmap> m_buildSmokeFrames;

    int m_buildProgress;
    int m_smokeFrameIndex;

    bool m_isBuilt;
    bool m_isUpdateMenuShown;
    QGraphicsPixmapItem *m_scopeItem;
    bool m_hasBasePosition;
    QPointF m_basePosition;
};

#endif // BASE_TOWER_H
