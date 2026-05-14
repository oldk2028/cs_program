#include "Data.h"

gameData *gameData::m_instance = nullptr;

gameData::gameData(QObject *parent) : QObject(parent), m_settings("teamName", "gameName")
{
    // 加载代码
    m_curLevel = m_settings.value("curLevel", 0).toInt();
    m_unlocked = m_settings.value("unlocked", 1).toInt();
}

gameData *gameData::instance()
{
    if (!m_instance)
        m_instance = new gameData();
    return m_instance;
}

int gameData::getCurLevel() const { return m_curLevel; }
void gameData::setCurLevel(const int &cl) {
    if (m_curLevel == cl)
        return;
    m_curLevel = cl;
    m_settings.setValue("curLevel", m_curLevel);
    emit curLevelChanged();
}
int gameData::getUnlocked() const { return m_unlocked; }
void gameData::setUnlocked(const int& u){
    if (m_unlocked == u)
        return;
    m_unlocked = u;
    m_settings.setValue("unlocked", m_unlocked);
    emit unlockedChanged();
}
int gameData::getTotalLevel() const { return 15; }

// // 新值模板--userName
// m_userName = m_settings.value("userName", "").toString();
// // Getter
// QString AppSettings::userName() const { return m_userName; }
// // Setter
// void AppSettings::setUserName(const QString &name)
// {
//     if (m_userName == name)
//         return;
//     m_userName = name;
//     m_settings.setValue("userName", m_userName);
//     emit userNameChanged();
// }