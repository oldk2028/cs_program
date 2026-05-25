#include "WaveManager.h"

#include "EventBus.h"

WaveManager::WaveManager(QObject *parent):QObject(parent){
    connect(&m_spawnTimer,&QTimer::timeout,this,&WaveManager::spawnEnemy);
}

void WaveManager::setWaves(const QList<WaveData> &waves){
    m_waves=waves;
    reset();
}

void WaveManager::reset(){
    m_spawnTimer.stop();
    m_currentWaveIndex=-1;
    m_spawnedInCurrentWave=0;
    emit EventBus::instance()->waveChanged(0, totalWaves());
}

void WaveManager::startNextWave(){
    if(m_currentWaveIndex+1>=m_waves.size()){
        emit EventBus::instance()->messageRaised(" "); //待补充
        return;
    }

    ++m_currentWaveIndex;
    m_spawnedInCurrentWave=0;

    const WaveData &wave = m_waves.at(m_currentWaveIndex);
    emit EventBus::instance()->waveChanged(currentWaveNumber(), totalWaves());
    emit EventBus::instance()->messageRaised(QString(" "))  //待补充
    m_spawnTimer.start(wave.spawnIntervalMs);
}

void WaveManager::stop(){
    m_spawnTimer.stop();
}

void WaveManager::resumeCurrentWave(){
    if(m_currentWaveIndex<0||m_currentWaveIndex>=m_waves.size()||isRunning()){
        return;
    }
    m_spawnTimer.start(m_waves.at(m_currentWaveIndex).spawnIntervalMs);
    emit EventBus::instance()->messageRaised(QString(" "));  //待补充
}

int WaveManager::currentWaveNumber() const{
    return m_currentWaveIndex+1;
}

int WaveManager::totalWaves() const{
    return m_waves.size();
}

bool WaveManager::isRunning() const{
    return m_spawnTimer.isActive();
}

void WaveManager::spawnEnemy(){
    if(m_currentWaveIndex<0||m_currentWaveIndex>=m_waves.size()){
        m_spawnTimer.stop();
        return;
    }

    const WaveData &wave=m_waves.at(m_currentWaveIndex);
    emit EventBus::instance()->enemySpawnRequested(wave.enemyType);

    ++m_spawnedInCurrentWave;
    if(m_spawnedInCurrentWave>=wave.enemyCount){
        m_spawnTimer.stop();
        emit EventBus::instance()->messageRaised(QString(" ").arg(currentWaveNumber())); //待补充
    }
}