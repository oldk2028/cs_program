#ifndef SOUND_MANAGER_H
#define SOUND_MANAGER_H

#include <QObject>
#include <QSoundEffect>

//统一管理游戏里的短音效
class SoundManager : public QObject
{
    Q_OBJECT

public:
    //第一次播放音效前调用，负责加载所有短音效资源
    static void init();

    //建造开始音效
    static void playTowerBuilding();

    //箭塔建造完成音效
    static void playArcherReady();

    //弓箭释放音效
    static void playArrowRelease();

    //弓箭命中敌人音效
    static void playArrowHit();

    //法师塔建造完成音效
    static void playMageReady();

    //法师塔发射魔法弹音效
    static void playMageShot();

    //炮塔建造完成音效
    static void playArtilleryReady();

    //炮弹爆炸音效
    static void playBomb();

    //兵营建造完成音效
    static void playBarrackReady();

    //门帘打开释放士兵音效
    static void playTowerOpenDoor();

    //开始战斗，播放战斗音效
    static void startSoldiersFighting();

    //结束战斗，中断战斗音效
    static void stopSoldiersFighting();

    //统一设置音效音量
    static void setVolume(qreal volume);

private:
    explicit SoundManager(QObject *parent = nullptr);

    //获取单例对象
    static SoundManager *instance();

private:
    QSoundEffect m_towerBuilding;
    QSoundEffect m_archerReady;
    QSoundEffect m_arrowRelease;
    QSoundEffect m_arrowHit;
    QSoundEffect m_mageReady;
    QSoundEffect m_mageShot;
    QSoundEffect m_artilleryReady;
    QSoundEffect m_bomb;

    QSoundEffect m_barrackReady;
    QSoundEffect m_towerOpenDoor;
    QSoundEffect m_soldiersFighting;
    //避免一个士兵结束战斗时，战斗音效就被停掉了
    int m_soldiersFightingCount = 0;

    bool m_initialized;
};

#endif // SOUND_MANAGER_H
