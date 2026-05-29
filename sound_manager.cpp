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

    manager->setVolume(10.0);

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

void SoundManager::playArrowHit()
{
    init();

    SoundManager *manager = instance();
    manager->m_arrowHit.stop();
    manager->m_arrowHit.play();
}
