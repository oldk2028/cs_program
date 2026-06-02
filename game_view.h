#ifndef GAME_VIEW_H
#define GAME_VIEW_H

#include <QGraphicsView>
#include <QPointer>
#include <QTimer>
#include <QVector>

class ArcherTowerLv1;
class BaseEnemy;
class BaseTower;
class GameSettings;
class QGraphicsItem;
class QGraphicsPathItem;
class QGraphicsPixmapItem;
class QGraphicsRectItem;
class QGraphicsScene;
class QGraphicsSimpleTextItem;

class GameView : public QGraphicsView
{
    Q_OBJECT
public:
    explicit GameView(QWidget *parent = nullptr);
    void setGameSettings(GameSettings *settings);

public slots:
    void loadLevel(int levelId); // 根据关卡ID加载不同的关卡

public:
    void keyPressEvent(QKeyEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

signals:
    void gameLevelFinished(bool won); // 游戏结束信号（胜利/失败）
    void returnToMenuRequested();

private slots:
    void spawnNextEnemy();
    void onTowerClicked(BaseTower *tower);
    void onEnemyReachedGoal(BaseEnemy *enemy);
    void onEnemyKilled(BaseEnemy *enemy);
    void advanceNextWaveCoinAnimation();
    void onNextWaveTimerTimeout();

private:
    struct TowerSlot {
        QPointF pos;
        QGraphicsPixmapItem *item = nullptr;
        QGraphicsPixmapItem *holderItem = nullptr;
        QPointer<BaseTower> tower;
    };

    struct WaveConfig {
        int count = 0;
        int intervalMs = 900;
    };

    void setupLevel3();
    void setupHud();
    void setupTowerSlots();
    void setupPath();
    void updateHud();
    QVector<QVector<QPointF>> loadLevel3Paths() const;
    QPointF mapLevelPoint(qreal x, qreal y) const;
    void showMessage(const QString &message);
    void setGamePaused(bool paused);
    void showPauseMenu();
    void hidePauseMenu();
    void showSettingsMenu();
    void hideSettingsMenu();
    void rebuildSettingsMenu();
    QGraphicsPixmapItem *makeSettingsIconButton(const QPointF &pos,
                                                const QString &iconSource,
                                                int action,
                                                const QString &tip);
    QGraphicsSimpleTextItem *makeSettingsLabel(const QPointF &pos, const QString &text, int size = 20);
    void restartLevel();
    QGraphicsPixmapItem *makePauseButton(const QPointF &pos, const QString &text, int action);
    void buildTowerAt(int slotIndex);
    void buildTowerAt(int slotIndex, int towerKind);
    void showBuildMenu(int slotIndex);
    void hideBuildMenu();
    QGraphicsPixmapItem *makeBuildButton(const QPointF &pos,
                                         const QPixmap &icon,
                                         int action,
                                         int cost,
                                         const QString &tip);
    void selectTower(BaseTower *tower);
    void clearSelectedTower();
    void positionTowerActionButtons();
    void upgradeSelectedTower();
    void sellSelectedTower();
    void startNextWave(bool manualSkip);
    void scheduleNextWave();
    void setNextWavePromptVisible(bool visible);
    void cleanupEnemy(BaseEnemy *enemy);
    void checkWin();
    QGraphicsPixmapItem *makeButton(const QPointF &pos, const QString &text, int action);

private:
    QGraphicsScene *m_scene; // 游戏场景，塔、敌人、箭
    QVector<QVector<QPointF>> m_paths;
    QVector<TowerSlot> m_slots;
    QVector<QPointer<BaseEnemy>> m_enemies;
    QVector<WaveConfig> m_waves;
    QVector<QGraphicsItem *> m_pauseItems;
    QVector<QGraphicsItem *> m_buildMenuItems;
    QVector<QGraphicsItem *> m_settingsItems;

    QTimer m_spawnTimer;
    QTimer m_nextWaveAnimTimer;
    QTimer m_nextWaveTimer;
    bool m_paused;
    bool m_spawnTimerWasActive;
    bool m_nextWaveAnimWasActive;
    bool m_nextWaveTimerWasActive;
    bool m_waitingForNextWave;
    bool m_settingsMenuVisible;
    int m_currentWave;
    int m_spawnedInWave;
    int m_gold;
    int m_lives;
    int m_nextWaveBonus;
    int m_nextWaveCoinFrame;
    int m_buildMenuSlotIndex;

    QPointer<BaseTower> m_selectedTower;
    QPointer<GameSettings> m_gameSettings;
    QGraphicsSimpleTextItem *m_goldText;
    QGraphicsSimpleTextItem *m_livesText;
    QGraphicsSimpleTextItem *m_waveText;
    QGraphicsSimpleTextItem *m_messageText;
    QGraphicsPixmapItem *m_upgradeButton;
    QGraphicsPixmapItem *m_sellButton;
    QGraphicsPixmapItem *m_towerMenuRing;
    QGraphicsPixmapItem *m_towerNextWaveButton;
    QGraphicsPixmapItem *m_nextWaveButton;
    QGraphicsPixmapItem *m_pauseButton;
    QGraphicsPixmapItem *m_settingsButton;
    QGraphicsPixmapItem *m_nextWaveCoin;
    QVector<QPixmap> m_nextWaveCoinFrames;
};

#endif // GAME_VIEW_H
