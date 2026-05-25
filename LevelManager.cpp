
#include "core/LevelManager.h"
#include "core/EventBus.h"

#include <QtGlobal>

LevelManager::LevelManager(QObject *parent):QObject(parent){ }

void LevelManager::setLevel(const LevelData &level){
    m_currentLevel=level;
    resetRuntimeState();
    emit EventBus::instance()->levelLoaded(m_currentLevel.name);
}

const LevelData &LevelManager::currentLevel() const{
    return m_currentLevel;
}

int LevelManager::gold() const{
    return m_gold;
}

int LevelManager::lives() const{
    return m_lives;
}

int LevelManager::totalWaves() const{
    return m_currentLevel.waves.size();
}

bool LevelManager::spendGold(int amount){
    if(amount<0||m_gold<amount){
        return false;
    }
    m_gold-=amount;
    emit EventBus::instance()->goldChanged( );//
    return true;
}

void LevelManager::addGold(int amount)
{
    if (amount<=0){
        return;
    }
    m_gold+=amount;
    emit EventBus::instance()->goldChanged( );//
}

void LevelManager::loseLife(int amount){
    if(amount<=0){
        return;
    }
    m_lives=qMax(0,m_lives-amount);
    emit EventBus::instance()->livesChanged( );//
}

void LevelManager::returnInitialState(){
    m_gold=m_currentLevel.initialGold;
    m_lives=m_currentLevel.initialLives;
    emit EventBus::instance()->goldChanged( );//
    emit EventBus::instance()->livesChanged( );//
}