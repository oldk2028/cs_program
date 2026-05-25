#include "WaveManager.h"
#include "LevelData.h"

#include <QColor>
#include <QObject>
#include <QTimer>

#include <QVariantList>

//统一入口
class GameManager:public QObject{
    Q_OBJECT
    //QML读取属属性，实现界面同步
    Q_PROPERTY(QString stateText READ stateText NOTIFY stateTextChanged)
    Q_PROPERTY(QString levelName READ levelName NOTIFY levelNameChanged)
    Q_PROPERTY(QString message READ message NOTIFY messageChanged)
    Q_PROPERTY(int gold READ gold NOTIFY goldChanged)
    Q_PROPERTY(int lives READ lives NOTIFY livesChanged)
    Q_PROPERTY(int currentWave READ currentWave NOTIFY waveInfoChanged)
    Q_PROPERTY(int totalWaves READ totalWaves NOTIFY waveInfoChanged)
    Q_PROPERTY(int sceneWidth READ sceneWidth NOTIFY geometryChanged)
    Q_PROPERTY(int sceneHeight READ sceneHeight NOTIFY geometryChanged)
    Q_PROPERTY(QVariantList pathPoints READ pathPoints NOTIFY geometryChanged)
    Q_PROPERTY(QVariantList towerSlots READ towerSlots NOTIFY geometryChanged)
    Q_PROPERTY(QVariantList enemies READ enemies NOTIFY enemiesChanged)
private:
    struct EnemyVisual {
       //补充敌人形象
    };

    void setState(State state);
    void refreshLevelGeometry();
    void clearEnemies();
    void updateGold(int gold);
    void updateLives(int lives);
    void updateWaveInfo(int currentWave, int totalWaves);
    void updateMessage(const QString &message);
    QVariantList convertPoints(const QList<QPointF> &points) const;
    QVariantList buildEnemyList() const;
    QString stateToString(State state) const;

    State m_state=State::Idle;
    LevelManager m_levelManager;
    WaveManager m_waveManager;
    QTimer m_tickTimer;
    QString m_stateText="Idle";
    QString m_levelName="Demo Level";
    QString m_message="Ready.";
    int m_gold=0;
    int m_lives=0;
    int m_currentWave=0;
    int m_totalWaves=0;
    int m_sceneWidth=1280;
    int m_sceneHeight=720;
    QVariantList m_pathPoints;
    QVariantList m_towerSlots;
    QList<EnemyVisual> m_enemyVisuals;
    int m_nextEnemyId=1;

public:
    //游戏整体状态
    enum class State {
        Idle,  //未开始
        Running,  //游戏中
        Paused,   //暂停
        GameOver  //结束
    };
    Q_ENUM(State)

    explicit GameManager(QObject *parent=nullptr);

    void initialize(const LevelData &level);

    State state() const;
    QString stateText() const;
    QString levelName() const;
    QString message() const;
    int gold() const;
    int lives() const;
    int currentWave() const;
    int totalWaves() const;
    int sceneWidth() const;
    int sceneHeight() const;
    QVariantList pathPoints() const;
    QVariantList towerSlots() const;
    QVariantList enemies() const;

    LevelManager *levelManager();
    WaveManager *waveManager();

    Q_INVOKABLE void startGame();
    Q_INVOKABLE void pauseGame();
    Q_INVOKABLE void resumeGame();
    Q_INVOKABLE void stopGame();

signals:
    void stateTextChanged();
    void levelNameChanged();
    void messageChanged();
    void goldChanged();
    void livesChanged();
    void waveInfoChanged();
    void enemiesChanged();

private slots:
    void tick();
    void spawnEnemyVisual(const QString &enemyType);
};
