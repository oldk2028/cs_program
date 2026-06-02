#include "sound_manager.h"

#include <QUrl>
#include <QDebug>
#include <QtGlobal>

SoundManager::SoundManager(QObject *parent)
    : QObject(parent),
    m_soldiersFightingCount(0),
    m_currentMusicKind(0),
    m_masterVolume(0.75),
    m_musicEnabled(true),
    m_effectsEnabled(true),
    m_buttonSoundEnabled(true),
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

    manager->m_towerBuilding.setSource(QUrl("qrc:/assets/sounds/tower_building.wav"));
    manager->m_archerReady.setSource(QUrl("qrc:/assets/sounds/archer_ready.wav"));
    manager->m_arrowRelease.setSource(QUrl("qrc:/assets/sounds/arrow_release_02.wav"));
    manager->m_arrowHit.setSource(QUrl("qrc:/assets/sounds/arrow_hit_02.wav"));
    manager->m_mageReady.setSource(QUrl("qrc:/assets/sounds/mage_ready.wav"));
    manager->m_mageShot.setSource(QUrl("qrc:/assets/sounds/mage_shot.wav"));
    manager->m_artilleryReady.setSource(QUrl("qrc:/assets/sounds/artillery_ready.wav"));
    manager->m_bomb.setSource(QUrl("qrc:/assets/sounds/sound_bomb.wav"));
    manager->m_barrackReady.setSource(QUrl("qrc:/assets/sounds/barrack_ready.wav"));
    manager->m_towerOpenDoor.setSource(QUrl("qrc:/assets/sounds/tower_open_door.wav"));
    manager->m_soldiersFighting.setSource(QUrl("qrc:/assets/sounds/soldiers_fighting.wav"));
    manager->m_towerUpgrade.setSource(QUrl("qrc:/assets/sounds/tower_upgrade.wav"));
    manager->m_towerSell.setSource(QUrl("qrc:/assets/sounds/tower_sell.wav"));
    manager->m_nextWave.setSource(QUrl("qrc:/assets/sounds/wave_incoming.wav"));
    manager->m_loseLife.setSource(QUrl("qrc:/assets/sounds/lose_life.wav"));
    manager->m_guiButton.setSource(QUrl("qrc:/assets/sounds/gui_button_common.wav"));
    manager->m_menuOpen.setSource(QUrl("qrc:/assets/sounds/gui_transition_open.wav"));
    manager->m_menuClose.setSource(QUrl("qrc:/assets/sounds/gui_transition_close.wav"));
    manager->m_victory.setSource(QUrl("qrc:/assets/sounds/victory_cheer.wav"));
    manager->m_defeat.setSource(QUrl("qrc:/assets/sounds/quest_failed.wav"));
    manager->m_cash.setSource(QUrl("qrc:/assets/sounds/cash.wav"));
    manager->m_mapMusic.setSource(QUrl("qrc:/assets/sounds/map_theme.wav"));
    manager->m_battleMusic.setSource(QUrl("qrc:/assets/sounds/battle_music.wav"));

    manager->m_soldiersFighting.setLoopCount(QSoundEffect::Infinite);
    manager->m_mapMusic.setLoopCount(QSoundEffect::Infinite);
    manager->m_battleMusic.setLoopCount(QSoundEffect::Infinite);
    manager->updateVolumes();

    manager->m_initialized = true;

    qDebug() << "SoundManager initialized";
}

void SoundManager::setVolume(qreal volume)
{
    setMasterVolume(volume);
}

void SoundManager::setMasterVolume(qreal volume)
{
    SoundManager *manager = instance();
    manager->m_masterVolume = qBound<qreal>(0.0, volume, 1.0);
    manager->updateVolumes();
}

void SoundManager::setMusicEnabled(bool enabled)
{
    SoundManager *manager = instance();
    manager->m_musicEnabled = enabled;
    manager->updateVolumes();

    if (!enabled) {
        manager->m_mapMusic.stop();
        manager->m_battleMusic.stop();
        return;
    }

    if (manager->m_currentMusicKind == 1) {
        manager->m_mapMusic.play();
    } else if (manager->m_currentMusicKind == 2) {
        manager->m_battleMusic.play();
    }
}

void SoundManager::setEffectsEnabled(bool enabled)
{
    SoundManager *manager = instance();
    manager->m_effectsEnabled = enabled;
    manager->updateVolumes();
    if (!enabled) {
        manager->m_soldiersFighting.stop();
    }
}

void SoundManager::setButtonSoundEnabled(bool enabled)
{
    SoundManager *manager = instance();
    manager->m_buttonSoundEnabled = enabled;
    manager->updateVolumes();
}

qreal SoundManager::masterVolume()
{
    return instance()->m_masterVolume;
}

bool SoundManager::musicEnabled()
{
    return instance()->m_musicEnabled;
}

bool SoundManager::effectsEnabled()
{
    return instance()->m_effectsEnabled;
}

bool SoundManager::buttonSoundEnabled()
{
    return instance()->m_buttonSoundEnabled;
}

void SoundManager::updateVolumes()
{
    const qreal effectVolume = m_effectsEnabled ? m_masterVolume : 0.0;
    const qreal buttonVolume = (m_effectsEnabled && m_buttonSoundEnabled) ? m_masterVolume : 0.0;
    const qreal musicVolume = m_musicEnabled ? m_masterVolume * 0.55 : 0.0;

    m_towerBuilding.setVolume(effectVolume);
    m_archerReady.setVolume(effectVolume);
    m_arrowRelease.setVolume(effectVolume);
    m_arrowHit.setVolume(effectVolume);
    m_mageReady.setVolume(effectVolume);
    m_mageShot.setVolume(effectVolume);
    m_artilleryReady.setVolume(effectVolume);
    m_bomb.setVolume(effectVolume);
    m_barrackReady.setVolume(effectVolume);
    m_towerOpenDoor.setVolume(effectVolume);
    m_soldiersFighting.setVolume(effectVolume);
    m_towerUpgrade.setVolume(effectVolume);
    m_towerSell.setVolume(effectVolume);
    m_nextWave.setVolume(effectVolume);
    m_loseLife.setVolume(effectVolume);
    m_victory.setVolume(effectVolume);
    m_defeat.setVolume(effectVolume);
    m_cash.setVolume(effectVolume);
    m_guiButton.setVolume(buttonVolume);
    m_menuOpen.setVolume(buttonVolume);
    m_menuClose.setVolume(buttonVolume);
    m_mapMusic.setVolume(musicVolume);
    m_battleMusic.setVolume(musicVolume);
}

void SoundManager::playEffect(QSoundEffect *effect)
{
    if (!m_effectsEnabled || !effect) {
        return;
    }
    effect->stop();
    effect->play();
}

void SoundManager::playButtonEffect(QSoundEffect *effect)
{
    if (!m_effectsEnabled || !m_buttonSoundEnabled || !effect) {
        return;
    }
    effect->stop();
    effect->play();
}

void SoundManager::startMusic(QSoundEffect *music, int musicKind)
{
    init();
    m_currentMusicKind = musicKind;
    if (!m_musicEnabled || !music) {
        return;
    }

    if (&m_mapMusic != music) {
        m_mapMusic.stop();
    }
    if (&m_battleMusic != music) {
        m_battleMusic.stop();
    }
    if (!music->isPlaying()) {
        music->play();
    }
}

void SoundManager::playTowerBuilding()
{
    init();

    SoundManager *manager = instance();
    manager->playEffect(&manager->m_towerBuilding);
}

void SoundManager::playArcherReady()
{
    init();

    SoundManager *manager = instance();
    manager->playEffect(&manager->m_archerReady);
}

void SoundManager::playArrowRelease()
{
    init();

    SoundManager *manager = instance();
    manager->playEffect(&manager->m_arrowRelease);
}

void SoundManager::playArrowHit()
{
    init();

    SoundManager *manager = instance();
    manager->playEffect(&manager->m_arrowHit);
}

void SoundManager::playMageReady()
{
    init();
    SoundManager *manager = instance();
    manager->playEffect(&manager->m_mageReady);
}

void SoundManager::playMageShot()
{
    init();
    SoundManager *manager = instance();
    manager->playEffect(&manager->m_mageShot);
}

void SoundManager::playArtilleryReady()
{
    init();
    SoundManager *manager = instance();
    manager->playEffect(&manager->m_artilleryReady);
}

void SoundManager::playBomb()
{
    init();
    SoundManager *manager = instance();
    manager->playEffect(&manager->m_bomb);
}

void SoundManager::playBarrackReady()
{
    init();
    SoundManager *manager = instance();
    manager->playEffect(&manager->m_barrackReady);
}

void SoundManager::playTowerOpenDoor()
{
    init();
    SoundManager *manager = instance();
    manager->playEffect(&manager->m_towerOpenDoor);
}

void SoundManager::startSoldiersFighting()
{
    init();
    SoundManager *manager = instance();
    if (!manager->m_effectsEnabled) {
        return;
    }
    ++manager->m_soldiersFightingCount;
    if (!manager->m_soldiersFighting.isPlaying()) {
        manager->m_soldiersFighting.play();
    }
}

void SoundManager::stopSoldiersFighting()
{
    init();
    SoundManager *manager = instance();
    if (manager->m_soldiersFightingCount > 0) {
        --manager->m_soldiersFightingCount;
    }
    if (manager->m_soldiersFightingCount <= 0) {
        manager->m_soldiersFightingCount = 0;
        manager->m_soldiersFighting.stop();
    }
}

void SoundManager::playTowerUpgrade()
{
    init();
    SoundManager *manager = instance();
    manager->playEffect(&manager->m_towerUpgrade);
}

void SoundManager::playTowerSell()
{
    init();
    SoundManager *manager = instance();
    manager->playEffect(&manager->m_towerSell);
}

void SoundManager::playNextWave()
{
    init();
    SoundManager *manager = instance();
    manager->playEffect(&manager->m_nextWave);
}

void SoundManager::playLoseLife()
{
    init();
    SoundManager *manager = instance();
    manager->playEffect(&manager->m_loseLife);
}

void SoundManager::playGuiButton()
{
    init();
    SoundManager *manager = instance();
    manager->playButtonEffect(&manager->m_guiButton);
}

void SoundManager::playMenuOpen()
{
    init();
    SoundManager *manager = instance();
    manager->playButtonEffect(&manager->m_menuOpen);
}

void SoundManager::playMenuClose()
{
    init();
    SoundManager *manager = instance();
    manager->playButtonEffect(&manager->m_menuClose);
}

void SoundManager::playVictory()
{
    init();
    SoundManager *manager = instance();
    manager->playEffect(&manager->m_victory);
}

void SoundManager::playDefeat()
{
    init();
    SoundManager *manager = instance();
    manager->playEffect(&manager->m_defeat);
}

void SoundManager::playCash()
{
    init();
    SoundManager *manager = instance();
    manager->playEffect(&manager->m_cash);
}

void SoundManager::startMapMusic()
{
    SoundManager *manager = instance();
    manager->startMusic(&manager->m_mapMusic, 1);
}

void SoundManager::startBattleMusic()
{
    SoundManager *manager = instance();
    manager->startMusic(&manager->m_battleMusic, 2);
}

void SoundManager::stopMusic()
{
    SoundManager *manager = instance();
    manager->m_currentMusicKind = 0;
    manager->m_mapMusic.stop();
    manager->m_battleMusic.stop();
}
