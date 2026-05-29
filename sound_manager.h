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

    bool m_initialized;
};

#endif // SOUND_MANAGER_H
