#include "GameManager.h"
#include "EventBus.h"
#include <QVariantMap>

GameManager::GameManager(QObject *parent):QObject(parent)
    connect(&m_tickTimer,&QTimer::timeout,this,&GameManager::tick);
    connect(EventBus::instance(),&EventBus::enemySpawnRequested,this,&GameManager::spawnEnemyVisual);
    connect(EventBus::instance(),&EventBus::goldChanged,this,&GameManager::updateGold);
    connect(EventBus::instance(),&EventBus::livesChanged,this,&GameManager::updateLives);
    connect(EventBus::instance(), &EventBus::waveChanged,this,&GameManager::updateWaveInfo);
    connect(EventBus::instance(), &EventBus::messageRaised,this,&GameManager::updateMessage);
    connect(EventBus::instance(), &EventBus::levelLoaded,this,[this](const QString &levelName){
                if(m_levelName==levelName){
                    return;
                }
                m_levelName=levelName;
                emit levelNameChanged();
                });
            

void GameManager::initialize(const LevelData &level){
    m_levelManager.setLevel(level);
    m_waveManager.setWaves(level.waves);
    refreshLevelGeometry();
    clearEnemies();
    setState(State::Idle);
    updateMessage(QString("Loaded %1.").arg(level.name));
}

GameManager::State GameManager::state() const{
    return m_state;
}

QString GameManager::stateText() const{
    return m_stateText;
}

QString GameManager::levelName() const{
    return m_levelName;
}

QString GameManager::message() const{
    return m_message;
}

int GameManager::gold() const{
    return m_gold;
}

int GameManager::lives() const{
    return m_lives;
}

int GameManager::currentWave() const{
    return m_currentWave;
}

int GameManager::totalWaves() const{
    return m_totalWaves;
}

int GameManager::sceneWidth() const{
    return m_sceneWidth;
}

int GameManager::sceneHeight() const{
    return m_sceneHeight;
}

QVariantList GameManager::pathPoints() const{
    return m_pathPoints;
}

QVariantList GameManager::towerSlots() const{
    return m_towerSlots;
}

QVariantList GameManager::enemies() const{
    return buildEnemyList();
}

LevelManager *GameManager::levelManager(){
    return &m_levelManager;
        return;
}

WaveManager *GameManager::waveManager(){
    return &m_waveManager;
}

void GameManager::startGame()
{
    if (m_state == State::Running) {
        return;
    }

    if (m_state == State::GameOver) {
        initialize(m_levelManager.currentLevel());
    }

    m_waveManager.reset();
    m_waveManager.startNextWave();
    m_tickTimer.start();
    setState(State::Running);
}

void GameManager::pauseGame()
{
    if (m_state != State::Running) {
        return;
    }

    m_tickTimer.stop();
    m_waveManager.stop();
    setState(State::Paused);
}

void GameManager::resumeGame()
{
    if (m_state != State::Paused) {
        return;
    }

    m_tickTimer.start();
    if (!m_waveManager.isRunning() && m_waveManager.currentWaveNumber() > 0) {
        m_waveManager.resumeCurrentWave();
    }
    setState(State::Running);
}

void GameManager::stopGame()
{
    m_tickTimer.stop();
    m_waveManager.stop();
    clearEnemies();
    setState(State::GameOver);
}


void GameManager::tick()
{
    if (m_enemyVisuals.isEmpty()) {
        return;
    }
    bool changed = false;
    for (int i = m_enemyVisuals.size() - 1; i >= 0; --i) {
        EnemyVisual &enemy = m_enemyVisuals[i];
        enemy.x += 1.5;
        changed = true;

        if (enemy.x > m_sceneWidth) {
            m_enemyVisuals.removeAt(i);
        }
    }

    if (changed) {
        emit enemiesChanged();
    }
}

void GameManager::spawnEnemyVisual(const QString &enemyType){
   //
}

void GameManager::setState(State state)
{
    const QString nextStateText = stateToString(state);
    const bool stateChanged = (m_state != state);
    const bool stateTextChangedNeeded = (m_stateText != nextStateText);

    m_state = state;
    m_stateText = nextStateText;

    if (stateTextChangedNeeded) {
        emit stateTextChanged();
    }

    if (stateChanged) {
        emit EventBus::instance()->gameStateChanged(m_stateText);
    }
}

void GameManager::refreshLevelGeometry()
{
    const LevelData &level = m_levelManager.currentLevel();
    m_sceneWidth = level.sceneSize.width();
    m_sceneHeight = level.sceneSize.height();
    m_pathPoints = convertPoints(level.pathPoints);
    m_towerSlots = convertPoints(level.towerSlots);
    m_totalWaves = level.waves.size();

    emit geometryChanged();
    emit waveInfoChanged();
}

void GameManager::clearEnemies()
{
    if (m_enemyVisuals.isEmpty()) {
        return;
    }

    m_enemyVisuals.clear();
    emit enemiesChanged();
}

void GameManager::updateGold(int gold)
{
    if (m_gold == gold) {
        return;
    }

    m_gold = gold;
    emit goldChanged();
}

void GameManager::updateLives(int lives)
{
    if (m_lives == lives) {
        return;
    }

    m_lives = lives;
    emit livesChanged();
}

void GameManager::updateWaveInfo(int currentWave, int totalWaves)
{
    if (m_currentWave == currentWave && m_totalWaves == totalWaves) {
        return;
    }

    m_currentWave = currentWave;
    m_totalWaves = totalWaves;
    emit waveInfoChanged();
}

void GameManager::updateMessage(const QString &message)
{
    if (m_message == message) {
        return;
    }
    m_message = message;
    emit messageChanged();
}

QVariantList GameManager::convertPoints(const QList<QPointF> &points) const
{
    QVariantList list;
    list.reserve(points.size());

    for (const QPointF &point : points) {
        QVariantMap item;
        item.insert("x", point.x());
        item.insert("y", point.y());
        list.append(item);
    }

    return list;
}

QVariantList GameManager::buildEnemyList() const
{
    m_enemyVisuals.clear();
    QVariantList list;
    list.reserve(m_enemyVisuals.size());

    for (const EnemyVisual &enemy : m_enemyVisuals) {
        QVariantMap item;
        item.insert(...)
    }
    return list;
}

void GameManager::clearEnemies(){
    m_enemyVisuals.clear();
}

QString GameManager::stateToString(State state) const{
    switch (state) {
    case State::Idle:
        return "Idle";
    case State::Running:
        return "Running";
    case State::Paused:
        return "Paused";
    case State::GameOver:
        return "GameOver";
    }
    return "Unknown";
}