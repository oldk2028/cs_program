#include "sound_manager.h"

#include <QUrl>
#include <QDebug>

SoundManager::SoundManager(QObject *parent)
    : QObject(parent),
    m_initialized(false)
{
}

SoundManager *SoundManager::instance()
{
    static SoundManager manager;
    return &manager;
}

void SoundManager::init()
{
    SoundManager *manager = instance();

    if (manager->m_initialized) {
        return;
    }

    manager->m_towerBuilding.setSource(QUrl("qrc:assets/sounds/tower_building.wav"));
    manager->m_archerReady.setSource(QUrl("qrc:assets/sounds/archer_ready.wav"));
    manager->m_arrowRelease.setSource(QUrl("qrc:assets/sounds/arrow_release_02.wav"));
    manager->m_arrowHit.setSource(QUrl("qrc:assets/sounds/arrow_hit_02.wav"));
    manager->m_mageReady.setSource(QUrl("qrc:/assets/sounds/mage_ready.wav"));
    manager->m_mageShot.setSource(QUrl("qrc:/assets/sounds/mage_shot.wav"));
    manager->m_artilleryReady.setSource(QUrl("qrc:/assets/sounds/artillery_ready.wav"));
    manager->m_bomb.setSource(QUrl("qrc:/assets/sounds/sound_bomb.wav"));
    manager->m_barrackReady.setSource(QUrl("qrc:/assets/sounds/barrack_ready.wav"));
    manager->m_towerOpenDoor.setSource(QUrl("qrc:/assets/sounds/tower_open_door.wav"));
    manager->m_soldiersFighting.setSource(QUrl("qrc:/assets/sounds/soldiers_fighting.wav"));

    manager->m_soldiersFighting.setLoopCount(QSoundEffect::Infinite);
    manager->setVolume(1.0);

    manager->m_initialized = true;

    qDebug() << "SoundManager initialized";
}

void SoundManager::setVolume(qreal volume)
{
    SoundManager *manager = instance();

    manager->m_towerBuilding.setVolume(volume);
    manager->m_archerReady.setVolume(volume);
    manager->m_arrowRelease.setVolume(volume);
    manager->m_arrowHit.setVolume(volume);
    manager->m_mageReady.setVolume(volume);
    manager->m_mageShot.setVolume(volume);
    manager->m_artilleryReady.setVolume(volume);
    manager->m_bomb.setVolume(volume);
    manager->m_barrackReady.setVolume(volume);
    manager->m_towerOpenDoor.setVolume(volume);
    manager->m_soldiersFighting.setVolume(volume);
}

void SoundManager::playTowerBuilding()
{
    init();

    //如果同一个音效短时间重复触发，先stop再play，保证能重新播放
    SoundManager *manager = instance();
    manager->m_towerBuilding.stop();
    manager->m_towerBuilding.play();
}

void SoundManager::playArcherReady()
{
    init();

    SoundManager *manager = instance();
    manager->m_archerReady.stop();
    manager->m_archerReady.play();
}

void SoundManager::playArrowRelease()
{
    init();

    SoundManager *manager = instance();
    manager->m_arrowRelease.stop();
    manager->m_arrowRelease.play();
}

void SoundManager::playMageReady()
{
    init();

    SoundManager *manager = instance();
    manager->m_mageReady.stop();
    manager->m_mageReady.play();
}

void SoundManager::playMageShot()
{
    init();

    SoundManager *manager = instance();
    manager->m_mageShot.stop();
    manager->m_mageShot.play();
}

void SoundManager::playArrowHit()
{
    init();

    SoundManager *manager = instance();
    manager->m_arrowHit.stop();
    manager->m_arrowHit.play();
}
void SoundManager::playArtilleryReady()
{

    init();

    SoundManager *manager = instance();
    manager->m_artilleryReady.stop();
    manager->m_artilleryReady.play();
}

void SoundManager::playBomb()
{

    init();

    SoundManager *manager = instance();
    manager->m_bomb.stop();
    manager->m_bomb.play();
}

void SoundManager::playBarrackReady()
{
    init();

    SoundManager *manager = instance();
    manager->m_barrackReady.stop();
    manager->m_barrackReady.play();
}

void SoundManager::playTowerOpenDoor()
{
    init();

    SoundManager *manager = instance();
    manager->m_towerOpenDoor.stop();
    manager->m_towerOpenDoor.play();
}

void SoundManager::startSoldiersFighting()
{
    init();

    SoundManager *manager = instance();

    manager->m_soldiersFightingCount++;

    if (!manager->m_soldiersFighting.isPlaying()) {
        manager->m_soldiersFighting.play();
    }
}

void SoundManager::stopSoldiersFighting()
{
    init();

    SoundManager *manager = instance();

    if (manager->m_soldiersFightingCount > 0) {
        manager->m_soldiersFightingCount--;
    }

    if (manager->m_soldiersFightingCount <= 0) {
        manager->m_soldiersFightingCount = 0;
        manager->m_soldiersFighting.stop();
    }
}
