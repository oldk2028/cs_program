#ifndef GAME_SETTINGS_H
#define GAME_SETTINGS_H

#include <QObject>

class GameSettings : public QObject
{
    Q_OBJECT
    Q_PROPERTY(qreal masterVolume READ masterVolume WRITE setMasterVolume NOTIFY masterVolumeChanged)
    Q_PROPERTY(bool musicEnabled READ musicEnabled WRITE setMusicEnabled NOTIFY musicEnabledChanged)
    Q_PROPERTY(bool effectsEnabled READ effectsEnabled WRITE setEffectsEnabled NOTIFY effectsEnabledChanged)
    Q_PROPERTY(bool buttonSoundEnabled READ buttonSoundEnabled WRITE setButtonSoundEnabled NOTIFY buttonSoundEnabledChanged)

public:
    explicit GameSettings(QObject *parent = nullptr);

    qreal masterVolume() const;
    bool musicEnabled() const;
    bool effectsEnabled() const;
    bool buttonSoundEnabled() const;

public slots:
    void setMasterVolume(qreal volume);
    void setMusicEnabled(bool enabled);
    void setEffectsEnabled(bool enabled);
    void setButtonSoundEnabled(bool enabled);

    Q_INVOKABLE void playButtonSound();
    Q_INVOKABLE void playMenuOpen();
    Q_INVOKABLE void playMenuClose();

signals:
    void masterVolumeChanged();
    void musicEnabledChanged();
    void effectsEnabledChanged();
    void buttonSoundEnabledChanged();

private:
    qreal m_masterVolume;
    bool m_musicEnabled;
    bool m_effectsEnabled;
    bool m_buttonSoundEnabled;
};

#endif // GAME_SETTINGS_H
