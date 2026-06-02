#include "game_settings.h"

#include "sound_manager.h"

#include <QtGlobal>

GameSettings::GameSettings(QObject *parent)
    : QObject(parent),
      m_masterVolume(0.75),
      m_musicEnabled(true),
      m_effectsEnabled(true),
      m_buttonSoundEnabled(true)
{
    SoundManager::setMasterVolume(m_masterVolume);
    SoundManager::setMusicEnabled(m_musicEnabled);
    SoundManager::setEffectsEnabled(m_effectsEnabled);
    SoundManager::setButtonSoundEnabled(m_buttonSoundEnabled);
}

qreal GameSettings::masterVolume() const
{
    return m_masterVolume;
}

bool GameSettings::musicEnabled() const
{
    return m_musicEnabled;
}

bool GameSettings::effectsEnabled() const
{
    return m_effectsEnabled;
}

bool GameSettings::buttonSoundEnabled() const
{
    return m_buttonSoundEnabled;
}

void GameSettings::setMasterVolume(qreal volume)
{
    const qreal clamped = qBound<qreal>(0.0, volume, 1.0);
    if (qFuzzyCompare(m_masterVolume, clamped)) {
        return;
    }

    m_masterVolume = clamped;
    SoundManager::setMasterVolume(m_masterVolume);
    emit masterVolumeChanged();
}

void GameSettings::setMusicEnabled(bool enabled)
{
    if (m_musicEnabled == enabled) {
        return;
    }

    m_musicEnabled = enabled;
    SoundManager::setMusicEnabled(m_musicEnabled);
    emit musicEnabledChanged();
}

void GameSettings::setEffectsEnabled(bool enabled)
{
    if (m_effectsEnabled == enabled) {
        return;
    }

    m_effectsEnabled = enabled;
    SoundManager::setEffectsEnabled(m_effectsEnabled);
    emit effectsEnabledChanged();
}

void GameSettings::setButtonSoundEnabled(bool enabled)
{
    if (m_buttonSoundEnabled == enabled) {
        return;
    }

    m_buttonSoundEnabled = enabled;
    SoundManager::setButtonSoundEnabled(m_buttonSoundEnabled);
    emit buttonSoundEnabledChanged();
}

void GameSettings::playButtonSound()
{
    SoundManager::playGuiButton();
}

void GameSettings::playMenuOpen()
{
    SoundManager::playMenuOpen();
}

void GameSettings::playMenuClose()
{
    SoundManager::playMenuClose();
}
