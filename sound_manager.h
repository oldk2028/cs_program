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
    static void playMageReady();
    static void playMageShot();
    static void playArtilleryReady();
    static void playBomb();
    static void playBarrackReady();
    static void playTowerOpenDoor();
    static void startSoldiersFighting();
    static void stopSoldiersFighting();
    static void playTowerUpgrade();
    static void playTowerSell();
    static void playNextWave();
    static void playLoseLife();
    static void playGuiButton();
    static void playMenuOpen();
    static void playMenuClose();
    static void playVictory();
    static void playDefeat();
    static void playCash();

    static void startMapMusic();
    static void startBattleMusic();
    static void stopMusic();

    //统一设置音效音量
    static void setVolume(qreal volume);
    static void setMasterVolume(qreal volume);
    static void setMusicEnabled(bool enabled);
    static void setEffectsEnabled(bool enabled);
    static void setButtonSoundEnabled(bool enabled);
    static qreal masterVolume();
    static bool musicEnabled();
    static bool effectsEnabled();
    static bool buttonSoundEnabled();

private:
    explicit SoundManager(QObject *parent = nullptr);

    //获取单例对象
    static SoundManager *instance();
    void playEffect(QSoundEffect *effect);
    void playButtonEffect(QSoundEffect *effect);
    void startMusic(QSoundEffect *music, int musicKind);
    void updateVolumes();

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
    QSoundEffect m_towerUpgrade;
    QSoundEffect m_towerSell;
    QSoundEffect m_nextWave;
    QSoundEffect m_loseLife;
    QSoundEffect m_guiButton;
    QSoundEffect m_menuOpen;
    QSoundEffect m_menuClose;
    QSoundEffect m_victory;
    QSoundEffect m_defeat;
    QSoundEffect m_cash;
    QSoundEffect m_mapMusic;
    QSoundEffect m_battleMusic;

    int m_soldiersFightingCount;
    int m_currentMusicKind;
    qreal m_masterVolume;
    bool m_musicEnabled;
    bool m_effectsEnabled;
    bool m_buttonSoundEnabled;
    bool m_initialized;
};

#endif // SOUND_MANAGER_H
