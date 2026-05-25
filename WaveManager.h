#include "WaveData.h"

#include <QObject>
#include <QTimer>
//负责管理波次
class WaveManager:public QObject{
    Q_OBJECT

private:
    QList<WaveData> m_waves; //全部波次
    QTimer m_spawnTimer; //定时器
    int m_currentWaveIndex=-1; //当前波次
    int m_spawnedInCurrentWave=0; //当前出怪个数

public:
    explicit WaveManager(QObject *parent=nullptr);

    void setWaves(const QList<WaveData> &waves); //设置波次（等待接入WaveData.h
    void reset(); 
    void startNextWave();
    void stop(); //暂停游戏
    void resumeCurrentWave(); //恢复游戏
    

    int currentWaveNumber() const;
    int totalWaves() const;
    bool isRunning() const;

private slots:
    void spawnEnemy();
};