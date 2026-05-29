#pragma once

#include <QObject>
#include <QSettings>

class gameData : public QObject
{
    Q_OBJECT

    Q_PROPERTY(int curLevel
               READ getCurLevel
               WRITE setCurLevel
               NOTIFY curLevelChanged)
    Q_PROPERTY(int unlocked 
               READ getUnlocked 
               WRITE setUnlocked
               NOTIFY unlockedChanged)
    Q_PROPERTY(int totalLevel 
               READ getTotalLevel
               CONSTANT)

public:
    static gameData *instance();

    int getCurLevel() const;
    void setCurLevel(const int &cl);
    int getUnlocked() const;
    void setUnlocked(const int &u);
    int getTotalLevel() const;

signals:
    void curLevelChanged();
    void unlockedChanged();

private:
    explicit gameData(QObject *parent = nullptr);
    static gameData *m_instance;
    QSettings m_settings;
    int m_curLevel;
    int m_unlocked;
};

// // 添加新值模板--curLevel
// Q_PROPERTY(int curLevel
//     READ getCurLevel
//     WRITE setCurLevel
//     NOTIFY curLevelChanged)
// int getCurLevel() const;
// void setCurLevel(const int &cl);
// void curLevelChanged();
// int m_curLevel;