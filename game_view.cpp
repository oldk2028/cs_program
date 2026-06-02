#include "game_view.h"

#include "archer_tower_lv1.h"
#include "arrow.h"
#include "artillery_tower_lv1.h"
#include "barracks_tower_lv1.h"
#include "base_enemy.h"
#include "base_tower.h"
#include "game_settings.h"
#include "mage_tower_lv1.h"
#include "sound_manager.h"
#include "wolf.h"

#include <QBrush>
#include <QColor>
#include <QFile>
#include <QGraphicsPathItem>
#include <QGraphicsPixmapItem>
#include <QGraphicsRectItem>
#include <QGraphicsScene>
#include <QGraphicsSimpleTextItem>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QScrollBar>
#include <QTransform>
#include <QXmlStreamReader>
#include <QtMath>
#include <QtGlobal>

namespace {
constexpr int SceneWidth = 1280;
constexpr int SceneHeight = 720;
constexpr qreal LevelStageWidth = 1200.0;
constexpr qreal LevelStageHeight = 1000.0;
constexpr int ArcherBuildCost = 70;
constexpr int MageBuildCost = 100;
constexpr int ArtilleryBuildCost = 120;
constexpr int BarracksBuildCost = 70;
constexpr int KillReward = 12;
constexpr int FirstWaveDelayMs = 2500;
constexpr int NextWaveDelayMs = 9000;
constexpr int SlotDataRole = 1001;
constexpr int ActionDataRole = 1002;
constexpr int ActionUpgrade = 1;
constexpr int ActionSell = 2;
constexpr int ActionNextWave = 3;
constexpr int ActionPause = 4;
constexpr int ActionResume = 5;
constexpr int ActionRestart = 6;
constexpr int ActionReturnMenu = 7;
constexpr int ActionSettings = 8;
constexpr int ActionCloseSettings = 9;
constexpr int ActionVolumeDown = 10;
constexpr int ActionVolumeUp = 11;
constexpr int ActionToggleMusic = 12;
constexpr int ActionToggleEffects = 13;
constexpr int ActionToggleButtonSound = 14;
constexpr int ActionBuildArcher = 20;
constexpr int ActionBuildMage = 21;
constexpr int ActionBuildArtillery = 22;
constexpr int ActionBuildBarracks = 23;

QPixmap guiFrame(int x, int y, int w, int h, bool rotated = false)
{
    static QPixmap sheet(":/assets/ingame_gui-hd.png");
    if (sheet.isNull()) {
        return QPixmap();
    }

    QPixmap frame = sheet.copy(x, y, w, h);
    if (rotated) {
        frame = frame.transformed(QTransform().rotate(-90), Qt::SmoothTransformation);
    }
    return frame;
}

QPixmap level3Frame(int x, int y, int w, int h, bool rotated = false)
{
    static QPixmap sheet(":/assets/sprite_level3_2-hd.png");
    if (sheet.isNull()) {
        return QPixmap();
    }

    QPixmap frame = sheet.copy(x, y, w, h);
    if (rotated) {
        frame = frame.transformed(QTransform().rotate(90), Qt::SmoothTransformation);
    }
    return frame;
}

QPixmap desertFrame(int x, int y, int w, int h, bool rotated = false)
{
    static QPixmap sheet(":/assets/enemies_desert_3-hd.png");
    if (sheet.isNull()) {
        return QPixmap();
    }

    QPixmap frame = sheet.copy(x, y, w, h);
    if (rotated) {
        frame = frame.transformed(QTransform().rotate(90), Qt::SmoothTransformation);
    }
    return frame;
}

QPixmap commonFrame(int x, int y, int w, int h, bool rotated = false)
{
    static QPixmap sheet(":/assets/common_spritesheet_16_a_2-hd.png");
    if (sheet.isNull()) {
        return QPixmap();
    }

    QPixmap frame = sheet.copy(x, y, w, h);
    if (rotated) {
        frame = frame.transformed(QTransform().rotate(90), Qt::SmoothTransformation);
    }
    return frame;
}

QVector<QPointF> offsetLevelPath(const QVector<QPointF> &path, qreal distance)
{
    if (path.size() < 2 || qFuzzyIsNull(distance)) {
        return path;
    }

    QVector<QPointF> result;
    result.reserve(path.size());

    for (int i = 0; i < path.size(); ++i) {
        QPointF tangent;
        if (i == 0) {
            tangent = path[1] - path[0];
        } else if (i == path.size() - 1) {
            tangent = path[i] - path[i - 1];
        } else {
            tangent = path[i + 1] - path[i - 1];
        }

        const qreal length = qSqrt(tangent.x() * tangent.x() + tangent.y() * tangent.y());
        if (qFuzzyIsNull(length)) {
            result.append(path[i]);
            continue;
        }

        const QPointF normal(-tangent.y() / length, tangent.x() / length);
        result.append(path[i] + normal * distance);
    }

    return result;
}
}

GameView::GameView(QWidget *parent)
    : QGraphicsView(parent),
      m_scene(new QGraphicsScene(this)),
      m_paused(false),
      m_spawnTimerWasActive(false),
      m_nextWaveAnimWasActive(false),
      m_nextWaveTimerWasActive(false),
      m_waitingForNextWave(false),
      m_settingsMenuVisible(false),
      m_currentWave(-1),
      m_spawnedInWave(0),
      m_gold(1300),
      m_lives(20),
      m_nextWaveBonus(35),
      m_nextWaveCoinFrame(0),
      m_buildMenuSlotIndex(-1),
      m_gameSettings(nullptr),
      m_goldText(nullptr),
      m_livesText(nullptr),
      m_waveText(nullptr),
      m_messageText(nullptr),
      m_upgradeButton(nullptr),
      m_sellButton(nullptr),
      m_towerMenuRing(nullptr),
      m_towerNextWaveButton(nullptr),
      m_nextWaveButton(nullptr),
      m_pauseButton(nullptr),
      m_settingsButton(nullptr),
      m_nextWaveCoin(nullptr)
{
    setScene(m_scene);
    setFixedSize(SceneWidth, SceneHeight);
    setSceneRect(0, 0, SceneWidth, SceneHeight);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setRenderHint(QPainter::Antialiasing);
    setRenderHint(QPainter::SmoothPixmapTransform);
    setMouseTracking(true);

    connect(&m_spawnTimer, &QTimer::timeout, this, &GameView::spawnNextEnemy);
    connect(&m_nextWaveAnimTimer, &QTimer::timeout, this, &GameView::advanceNextWaveCoinAnimation);
    connect(&m_nextWaveTimer, &QTimer::timeout, this, &GameView::onNextWaveTimerTimeout);
    m_nextWaveTimer.setSingleShot(true);
}

void GameView::setGameSettings(GameSettings *settings)
{
    m_gameSettings = settings;
}

void GameView::loadLevel(int levelId)
{
    Q_UNUSED(levelId);
    SoundManager::startBattleMusic();
    setupLevel3();
}

void GameView::setupLevel3()
{
    m_spawnTimer.stop();
    m_nextWaveAnimTimer.stop();
    m_nextWaveTimer.stop();
    if (m_selectedTower) {
        m_selectedTower->setSelectedForGame(false);
    }
    m_scene->clear();
    m_slots.clear();
    m_enemies.clear();
    m_pauseItems.clear();
    m_buildMenuItems.clear();
    m_settingsItems.clear();
    m_selectedTower.clear();
    m_paused = false;
    m_settingsMenuVisible = false;
    m_spawnTimerWasActive = false;
    m_nextWaveAnimWasActive = false;
    m_nextWaveTimerWasActive = false;
    m_waitingForNextWave = false;
    m_buildMenuSlotIndex = -1;

    m_currentWave = -1;
    m_spawnedInWave = 0;
    m_gold = 1300;
    m_lives = 20;
    m_nextWaveBonus = 35;

    m_paths = loadLevel3Paths();

    m_waves = {
        WaveConfig{8, 850},
        WaveConfig{12, 760},
        WaveConfig{14, 680},
        WaveConfig{18, 610},
        WaveConfig{20, 560},
        WaveConfig{12, 720}
    };

    QPixmap background = level3Frame(0, 0, 1200, 1000);
    if (!background.isNull()) {
        QGraphicsPixmapItem *bg = m_scene->addPixmap(
            background.scaled(SceneWidth, SceneHeight, Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
        bg->setZValue(-100);
    } else {
        m_scene->setBackgroundBrush(QBrush(QColor(82, 119, 76)));
    }

    setupPath();
    setupTowerSlots();
    setupHud();
    scheduleNextWave();
    showMessage("第三关准备完毕：下一波会自动到来，也可以点击金币提前开始。");
}

void GameView::setupPath()
{
    // 第三关背景图本身已经包含道路，这里只保留 m_paths 给敌人寻路，不再叠加手绘路径。
}

QPointF GameView::mapLevelPoint(qreal x, qreal y) const
{
    return QPointF(x * SceneWidth / LevelStageWidth,
                   y * SceneHeight / LevelStageHeight);
}

QVector<QVector<QPointF>> GameView::loadLevel3Paths() const
{
    QVector<QVector<QPointF>> roads;

    const QVector<QPointF> leftBottomEntrancePath = {
        mapLevelPoint(-60, 742),
        mapLevelPoint(85, 742),
        mapLevelPoint(155, 710),
        mapLevelPoint(225, 640),
        mapLevelPoint(330, 570),
        mapLevelPoint(505, 570),
        mapLevelPoint(590, 550),
        mapLevelPoint(650, 515),
        mapLevelPoint(650, 386),
        mapLevelPoint(610, 386),
        mapLevelPoint(420, 390),
        mapLevelPoint(265, 392),
        mapLevelPoint(212, 386),
        mapLevelPoint(218, 310),
        mapLevelPoint(265, 238),
        mapLevelPoint(358, 214),
        mapLevelPoint(468, 200),
        mapLevelPoint(545, 155),
        mapLevelPoint(555, 75),
        mapLevelPoint(555, -60)
    };

    const QVector<QPointF> rightUpperEntrancePath = {
        mapLevelPoint(1220, 795),
        mapLevelPoint(965, 795),
        mapLevelPoint(820, 795),
        mapLevelPoint(770, 750),
        mapLevelPoint(825, 690),
        mapLevelPoint(905, 650),
        mapLevelPoint(952, 590),
        mapLevelPoint(985, 480),
        mapLevelPoint(950, 390),
        mapLevelPoint(815, 386),
        mapLevelPoint(650, 386),
        mapLevelPoint(610, 386),
        mapLevelPoint(420, 390),
        mapLevelPoint(265, 392),
        mapLevelPoint(212, 386),
        mapLevelPoint(218, 310),
        mapLevelPoint(265, 238),
        mapLevelPoint(358, 214),
        mapLevelPoint(468, 200),
        mapLevelPoint(545, 155),
        mapLevelPoint(555, 75),
        mapLevelPoint(555, -60)
    };

    const QVector<qreal> laneOffsets = {-10.0, 0.0, 10.0};
    const QVector<QVector<QPointF>> centerLines = {
        leftBottomEntrancePath,
        rightUpperEntrancePath
    };

    for (const QVector<QPointF> &centerLine : centerLines) {
        for (qreal offset : laneOffsets) {
            roads.append(offsetLevelPath(centerLine, offset));
        }
    }

    return roads;
}

void GameView::setupTowerSlots()
{
    const QVector<QPointF> levelPositions = {
        QPointF(380, 95),
        QPointF(690, 95),
        QPointF(165, 225),
        QPointF(360, 285),
        QPointF(720, 240),
        QPointF(920, 255),
        QPointF(120, 525),
        QPointF(365, 470),
        QPointF(765, 535),
        QPointF(455, 675),
        QPointF(585, 715),
        QPointF(955, 728),
        QPointF(1088, 548),
        QPointF(1045, 735)
    };

    QPixmap buildablePixmap = desertFrame(542, 0, 62, 110, true);
    if (!buildablePixmap.isNull()) {
        buildablePixmap = buildablePixmap.transformed(QTransform().rotate(180), Qt::SmoothTransformation);
    }

    for (int i = 0; i < levelPositions.size(); ++i) {
        TowerSlot slot;
        slot.pos = mapLevelPoint(levelPositions[i].x(), levelPositions[i].y());

        if (!buildablePixmap.isNull()) {
            slot.item = m_scene->addPixmap(buildablePixmap);
            slot.item->setOffset(-buildablePixmap.width() / 2.0,
                                 -buildablePixmap.height() / 2.0);
            slot.item->setPos(slot.pos);
            slot.item->setZValue(-5);
            slot.item->setData(SlotDataRole, i);
            slot.item->setToolTip("点击建造箭塔");
            slot.holderItem = slot.item;
        }
        m_slots.append(slot);
    }
}

void GameView::setupHud()
{
    QFont hudFont("Arial", 17, QFont::Bold);
    QFont messageFont("Arial", 15, QFont::Bold);

    QPixmap hudCell = commonFrame(280, 472, 60, 40);
    if (!hudCell.isNull()) {
        QGraphicsPixmapItem *leftHud = m_scene->addPixmap(
            hudCell.scaled(270, 54, Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
        leftHud->setPos(8, 8);
        leftHud->setZValue(200);

        QGraphicsPixmapItem *waveHud = m_scene->addPixmap(
            hudCell.scaled(150, 54, Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
        waveHud->setPos(286, 8);
        waveHud->setZValue(200);
    }

    QPixmap heartIcon = guiFrame(381, 109, 24, 22).scaled(28, 26, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    if (!heartIcon.isNull()) {
        QGraphicsPixmapItem *icon = m_scene->addPixmap(heartIcon);
        icon->setPos(26, 22);
        icon->setZValue(202);
    }

    QPixmap goldIcon = guiFrame(619, 795, 78, 68).scaled(38, 34, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    if (!goldIcon.isNull()) {
        QGraphicsPixmapItem *icon = m_scene->addPixmap(goldIcon);
        icon->setPos(134, 18);
        icon->setZValue(202);
    }

    QPixmap skullIcon = guiFrame(1062, 89, 42, 40, true).scaled(34, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    if (!skullIcon.isNull()) {
        QGraphicsPixmapItem *icon = m_scene->addPixmap(skullIcon);
        icon->setPos(306, 19);
        icon->setZValue(202);
    }

    m_goldText = m_scene->addSimpleText("", hudFont);
    m_goldText->setBrush(QBrush(QColor(255, 224, 84)));
    m_goldText->setPos(178, 23);
    m_goldText->setZValue(203);

    m_livesText = m_scene->addSimpleText("", hudFont);
    m_livesText->setBrush(QBrush(QColor(255, 238, 238)));
    m_livesText->setPos(62, 23);
    m_livesText->setZValue(203);

    m_waveText = m_scene->addSimpleText("", hudFont);
    m_waveText->setBrush(QBrush(Qt::white));
    m_waveText->setPos(348, 23);
    m_waveText->setZValue(203);

    Q_UNUSED(messageFont);
    m_messageText = nullptr;

    m_nextWaveButton = makeButton(QPointF(SceneWidth - 86, 18), QString(), ActionNextWave);
    m_pauseButton = makeButton(QPointF(SceneWidth - 150, 18), QString(), ActionPause);
    m_settingsButton = makeButton(QPointF(SceneWidth - 214, 18), QString(), ActionSettings);

    m_nextWaveCoinFrames.clear();
    const QVector<QRect> coinRects = {
        QRect(464, 51, 20, 20), QRect(383, 74, 20, 20), QRect(1901, 829, 20, 20),
        QRect(1796, 440, 20, 22), QRect(441, 51, 20, 20), QRect(2028, 823, 20, 20),
        QRect(418, 157, 20, 20), QRect(1795, 515, 20, 20), QRect(1795, 465, 20, 22),
        QRect(406, 74, 20, 20), QRect(2028, 846, 20, 20), QRect(1795, 490, 20, 22),
        QRect(383, 51, 20, 20), QRect(1901, 783, 20, 20), QRect(646, 206, 24, 36)
    };
    for (const QRect &rect : coinRects) {
        QPixmap frame = guiFrame(rect.x(), rect.y(), rect.width(), rect.height());
        if (!frame.isNull()) {
            m_nextWaveCoinFrames.append(frame.scaled(28, 28, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        }
    }
    if (!m_nextWaveCoinFrames.isEmpty()) {
        m_nextWaveCoinFrame = 0;
        m_nextWaveCoin = m_scene->addPixmap(m_nextWaveCoinFrames.first());
        m_nextWaveCoin->setPos(SceneWidth - 46, 12);
        m_nextWaveCoin->setZValue(214);
        m_nextWaveCoin->setData(ActionDataRole, ActionNextWave);
        m_nextWaveAnimTimer.start(80);
    }

    m_upgradeButton = makeButton(QPointF(SceneWidth - 180, SceneHeight - 96), QString(), ActionUpgrade);
    m_sellButton = makeButton(QPointF(SceneWidth - 96, SceneHeight - 96), QString(), ActionSell);
    QPixmap ringPixmap = guiFrame(0, 245, 242, 242).scaled(154, 154, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    if (!ringPixmap.isNull()) {
        m_towerMenuRing = m_scene->addPixmap(ringPixmap);
        m_towerMenuRing->setZValue(206);
        m_towerMenuRing->hide();
    }
    m_towerNextWaveButton = makeButton(QPointF(SceneWidth - 260, SceneHeight - 96), QString(), ActionNextWave);
    m_upgradeButton->hide();
    m_sellButton->hide();
    m_towerNextWaveButton->hide();

    updateHud();
}

QGraphicsPixmapItem *GameView::makeButton(const QPointF &pos, const QString &text, int action)
{
    QPixmap buttonPixmap = guiFrame(1065, 314, 56, 52);
    QPixmap iconPixmap;

    switch (action) {
    case ActionPause:
        buttonPixmap = guiFrame(1065, 314, 56, 52);
        break;
    case ActionSettings:
        buttonPixmap = guiFrame(1065, 314, 56, 52);
        iconPixmap = QPixmap(":/images/settings_gear.png").scaled(38, 36, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        break;
    case ActionNextWave:
        buttonPixmap = guiFrame(1065, 314, 56, 52);
        iconPixmap = guiFrame(1062, 89, 42, 40, true).scaled(42, 42, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        break;
    case ActionUpgrade:
        buttonPixmap = guiFrame(1065, 314, 56, 52);
        iconPixmap = guiFrame(1107, 89, 40, 40).scaled(40, 40, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        break;
    case ActionSell:
        buttonPixmap = guiFrame(1065, 314, 56, 52);
        iconPixmap = commonFrame(140, 430, 68, 60).scaled(42, 38, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        break;
    default:
        break;
    }

    if (buttonPixmap.isNull()) {
        buttonPixmap = QPixmap(72, 52);
        buttonPixmap.fill(QColor(54, 42, 28, 220));
    }

    QGraphicsPixmapItem *button = m_scene->addPixmap(buttonPixmap);
    button->setPos(pos);
    button->setZValue(210);
    button->setData(ActionDataRole, action);

    if (!iconPixmap.isNull()) {
        QGraphicsPixmapItem *icon = new QGraphicsPixmapItem(iconPixmap, button);
        icon->setPos((buttonPixmap.width() - iconPixmap.width()) / 2.0,
                     (buttonPixmap.height() - iconPixmap.height()) / 2.0);
        icon->setZValue(211);
        icon->setData(ActionDataRole, action);
    } else if (!text.isEmpty()) {
        QGraphicsSimpleTextItem *label = m_scene->addSimpleText(text, QFont("Arial", 13, QFont::Bold));
        label->setBrush(QBrush(QColor(255, 238, 178)));
        label->setPos(7, 16);
        label->setZValue(211);
        label->setParentItem(button);
        label->setData(ActionDataRole, action);
    }

    switch (action) {
    case ActionPause:
        button->setToolTip("暂停");
        break;
    case ActionSettings:
        button->setToolTip("设置");
        break;
    case ActionNextWave:
        button->setToolTip("提前开始下一波");
        break;
    case ActionUpgrade:
        button->setToolTip("升级防御塔");
        break;
    case ActionSell:
        button->setToolTip("删除防御塔");
        break;
    default:
        break;
    }

    return button;
}

void GameView::updateHud()
{
    if (m_goldText) {
        m_goldText->setText(QString::number(m_gold));
    }
    if (m_livesText) {
        m_livesText->setText(QString::number(m_lives));
    }
    if (m_waveText) {
        m_waveText->setText(QString("%1/%2波").arg(qMax(0, m_currentWave + 1)).arg(m_waves.size()));
    }
}

void GameView::advanceNextWaveCoinAnimation()
{
    if (!m_nextWaveCoin || m_nextWaveCoinFrames.isEmpty()) {
        return;
    }

    m_nextWaveCoinFrame = (m_nextWaveCoinFrame + 1) % m_nextWaveCoinFrames.size();
    m_nextWaveCoin->setPixmap(m_nextWaveCoinFrames.at(m_nextWaveCoinFrame));
}

void GameView::showMessage(const QString &message)
{
    Q_UNUSED(message);
}

void GameView::mousePressEvent(QMouseEvent *event)
{
    const QPointF scenePos = mapToScene(event->pos());
    const QList<QGraphicsItem *> clickedItems = m_scene->items(scenePos);

    for (QGraphicsItem *item : clickedItems) {
        const QVariant action = item->data(ActionDataRole);
        if (action.isValid()) {
            SoundManager::playGuiButton();
            switch (action.toInt()) {
            case ActionUpgrade:
                if (m_paused) {
                    return;
                }
                upgradeSelectedTower();
                return;
            case ActionSell:
                if (m_paused) {
                    return;
                }
                sellSelectedTower();
                return;
            case ActionNextWave:
                if (m_paused) {
                    return;
                }
                startNextWave(true);
                return;
            case ActionBuildArcher:
            case ActionBuildMage:
            case ActionBuildArtillery:
            case ActionBuildBarracks:
                if (m_paused) {
                    return;
                }
                buildTowerAt(m_buildMenuSlotIndex, action.toInt());
                return;
            case ActionPause:
                setGamePaused(true);
                return;
            case ActionSettings:
                setGamePaused(true);
                showSettingsMenu();
                return;
            case ActionResume:
                setGamePaused(false);
                return;
            case ActionRestart:
                restartLevel();
                return;
            case ActionReturnMenu:
                setGamePaused(false);
                emit returnToMenuRequested();
                return;
            case ActionCloseSettings:
                hideSettingsMenu();
                return;
            case ActionVolumeDown:
                if (m_gameSettings) {
                    m_gameSettings->setMasterVolume(m_gameSettings->masterVolume() - 0.1);
                } else {
                    SoundManager::setMasterVolume(SoundManager::masterVolume() - 0.1);
                }
                rebuildSettingsMenu();
                return;
            case ActionVolumeUp:
                if (m_gameSettings) {
                    m_gameSettings->setMasterVolume(m_gameSettings->masterVolume() + 0.1);
                } else {
                    SoundManager::setMasterVolume(SoundManager::masterVolume() + 0.1);
                }
                rebuildSettingsMenu();
                return;
            case ActionToggleMusic:
                if (m_gameSettings) {
                    m_gameSettings->setMusicEnabled(!m_gameSettings->musicEnabled());
                } else {
                    SoundManager::setMusicEnabled(!SoundManager::musicEnabled());
                }
                rebuildSettingsMenu();
                return;
            case ActionToggleEffects:
                if (m_gameSettings) {
                    m_gameSettings->setEffectsEnabled(!m_gameSettings->effectsEnabled());
                } else {
                    SoundManager::setEffectsEnabled(!SoundManager::effectsEnabled());
                }
                rebuildSettingsMenu();
                return;
            case ActionToggleButtonSound:
                if (m_gameSettings) {
                    m_gameSettings->setButtonSoundEnabled(!m_gameSettings->buttonSoundEnabled());
                } else {
                    SoundManager::setButtonSoundEnabled(!SoundManager::buttonSoundEnabled());
                }
                rebuildSettingsMenu();
                return;
            default:
                break;
            }
        }

        if (m_paused) {
            return;
        }

        const QVariant slotIndex = item->data(SlotDataRole);
        if (slotIndex.isValid()) {
            showBuildMenu(slotIndex.toInt());
            return;
        }
    }

    hideBuildMenu();
    QGraphicsView::mousePressEvent(event);
}

QGraphicsPixmapItem *GameView::makePauseButton(const QPointF &pos, const QString &text, int action)
{
    QPixmap pixmap;
    switch (action) {
    case ActionResume:
        pixmap = guiFrame(245, 245, 324, 122).scaled(230, 74, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        break;
    case ActionRestart:
        pixmap = guiFrame(1074, 0, 242, 86).scaled(230, 74, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        break;
    case ActionReturnMenu:
        pixmap = guiFrame(1033, 685, 290, 102).scaled(230, 74, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        break;
    default:
        pixmap = guiFrame(1033, 685, 290, 102).scaled(230, 74, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        break;
    }
    if (pixmap.isNull()) {
        pixmap = QPixmap(230, 74);
        pixmap.fill(QColor(80, 55, 35));
    }

    QGraphicsPixmapItem *button = m_scene->addPixmap(pixmap);
    button->setPos(pos);
    button->setZValue(502);
    button->setData(ActionDataRole, action);

    Q_UNUSED(text);
    return button;
}

void GameView::setGamePaused(bool paused)
{
    if (m_paused == paused) {
        return;
    }

    m_paused = paused;

    if (paused) {
        hideBuildMenu();
        m_spawnTimerWasActive = m_spawnTimer.isActive();
        m_nextWaveAnimWasActive = m_nextWaveAnimTimer.isActive();
        m_nextWaveTimerWasActive = m_nextWaveTimer.isActive();
        m_spawnTimer.stop();
        m_nextWaveAnimTimer.stop();
        m_nextWaveTimer.stop();

        for (QGraphicsItem *item : m_scene->items()) {
            if (BaseEnemy *enemy = dynamic_cast<BaseEnemy *>(item)) {
                enemy->setPaused(true);
            } else if (BaseTower *tower = dynamic_cast<BaseTower *>(item)) {
                tower->setPaused(true);
            } else if (Arrow *arrow = dynamic_cast<Arrow *>(item)) {
                arrow->setPaused(true);
            }
        }

        SoundManager::playMenuOpen();
        showPauseMenu();
        showMessage("游戏已暂停。");
        return;
    }

    for (QGraphicsItem *item : m_scene->items()) {
        if (BaseEnemy *enemy = dynamic_cast<BaseEnemy *>(item)) {
            enemy->setPaused(false);
        } else if (BaseTower *tower = dynamic_cast<BaseTower *>(item)) {
            tower->setPaused(false);
        } else if (Arrow *arrow = dynamic_cast<Arrow *>(item)) {
            arrow->setPaused(false);
        }
    }

    if (m_spawnTimerWasActive && m_currentWave >= 0 && m_currentWave < m_waves.size()) {
        m_spawnTimer.start(m_waves[m_currentWave].intervalMs);
    }
    if (m_nextWaveTimerWasActive && m_waitingForNextWave) {
        m_nextWaveTimer.start(NextWaveDelayMs);
    }
    if (m_nextWaveAnimWasActive && !m_nextWaveCoinFrames.isEmpty()) {
        m_nextWaveAnimTimer.start(80);
    }

    SoundManager::playMenuClose();
    hideSettingsMenu();
    hidePauseMenu();
    showMessage("游戏继续。");
}

void GameView::showPauseMenu()
{
    hidePauseMenu();

    QGraphicsRectItem *shade = m_scene->addRect(0, 0, SceneWidth, SceneHeight,
                                                Qt::NoPen,
                                                QBrush(QColor(0, 0, 0, 125)));
    shade->setZValue(499);
    m_pauseItems.append(shade);

    QPixmap panelPixmap = guiFrame(0, 866, 170, 150).scaled(430, 330, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    QGraphicsPixmapItem *panel = m_scene->addPixmap(panelPixmap);
    panel->setPos((SceneWidth - 430) / 2.0, 130);
    panel->setZValue(500);
    m_pauseItems.append(panel);

    m_pauseItems.append(makePauseButton(QPointF(SceneWidth / 2.0 - 115, 220), QString(), ActionResume));
    m_pauseItems.append(makePauseButton(QPointF(SceneWidth / 2.0 - 115, 300), QString(), ActionRestart));
    m_pauseItems.append(makePauseButton(QPointF(SceneWidth / 2.0 - 115, 380), QString(), ActionReturnMenu));
    QPixmap settingsBg(":/images/settings_icon_bg.png");
    if (settingsBg.isNull()) {
        settingsBg = guiFrame(1065, 314, 56, 52);
    }
    QGraphicsPixmapItem *settingsButton = m_scene->addPixmap(settingsBg.scaled(82, 72, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    settingsButton->setPos(SceneWidth / 2.0 + 142, 152);
    settingsButton->setZValue(502);
    settingsButton->setData(ActionDataRole, ActionSettings);
    settingsButton->setToolTip("设置");
    m_pauseItems.append(settingsButton);

    QPixmap settingsIcon(":/images/settings_gear.png");
    if (!settingsIcon.isNull()) {
        QPixmap scaledIcon = settingsIcon.scaled(58, 54, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        QGraphicsPixmapItem *iconItem = new QGraphicsPixmapItem(scaledIcon, settingsButton);
        iconItem->setPos((settingsButton->pixmap().width() - scaledIcon.width()) / 2.0,
                         (settingsButton->pixmap().height() - scaledIcon.height()) / 2.0);
        iconItem->setZValue(503);
        iconItem->setData(ActionDataRole, ActionSettings);
    }
}

void GameView::hidePauseMenu()
{
    for (QGraphicsItem *item : m_pauseItems) {
        if (!item) {
            continue;
        }
        m_scene->removeItem(item);
        delete item;
    }
    m_pauseItems.clear();
}

QGraphicsSimpleTextItem *GameView::makeSettingsLabel(const QPointF &pos, const QString &text, int size)
{
    QGraphicsSimpleTextItem *label = m_scene->addSimpleText(text, QFont("Arial", size, QFont::Bold));
    label->setBrush(QBrush(QColor(255, 238, 178)));
    label->setPos(pos);
    label->setZValue(514);
    m_settingsItems.append(label);
    return label;
}

QGraphicsPixmapItem *GameView::makeSettingsIconButton(const QPointF &pos,
                                                       const QString &iconSource,
                                                       int action,
                                                       const QString &tip)
{
    QPixmap bg(":/images/settings_icon_bg.png");
    if (bg.isNull()) {
        bg = guiFrame(1065, 314, 56, 52);
    }

    QPixmap scaledBg = bg.scaled(82, 72, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    QGraphicsPixmapItem *button = m_scene->addPixmap(scaledBg);
    button->setPos(pos);
    button->setZValue(514);
    button->setData(ActionDataRole, action);
    button->setToolTip(tip);
    m_settingsItems.append(button);

    QPixmap icon(iconSource);
    if (!icon.isNull()) {
        QPixmap scaled = icon.scaled(58, 54, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        QGraphicsPixmapItem *iconItem = new QGraphicsPixmapItem(scaled, button);
        iconItem->setPos((scaledBg.width() - scaled.width()) / 2.0,
                         (scaledBg.height() - scaled.height()) / 2.0);
        iconItem->setZValue(515);
        iconItem->setData(ActionDataRole, action);
    }

    return button;
}

void GameView::showSettingsMenu()
{
    hideSettingsMenu();
    m_settingsMenuVisible = true;

    QGraphicsRectItem *shade = m_scene->addRect(0, 0, SceneWidth, SceneHeight,
                                                Qt::NoPen,
                                                QBrush(QColor(0, 0, 0, 75)));
    shade->setZValue(509);
    m_settingsItems.append(shade);

    QPixmap panelPixmap(":/images/box.png");
    if (panelPixmap.isNull()) {
        panelPixmap = guiFrame(0, 866, 170, 150);
    }
    QGraphicsPixmapItem *panel = m_scene->addPixmap(panelPixmap.scaled(620, 430, Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
    panel->setPos((SceneWidth - 620) / 2.0, 145);
    panel->setZValue(510);
    m_settingsItems.append(panel);

    QGraphicsPixmapItem *closeButton = m_scene->addPixmap(QPixmap(":/images/settings_close.png").scaled(58, 56, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    closeButton->setPos(SceneWidth / 2.0 + 230, 172);
    closeButton->setZValue(516);
    closeButton->setData(ActionDataRole, ActionCloseSettings);
    closeButton->setToolTip("关闭设置");
    m_settingsItems.append(closeButton);

    makeSettingsLabel(QPointF(SceneWidth / 2.0 - 45, 188), "设置", 28);
    makeSettingsLabel(QPointF(SceneWidth / 2.0 - 220, 255), "音量", 20);

    const qreal masterVolume = m_gameSettings ? m_gameSettings->masterVolume() : SoundManager::masterVolume();
    const bool musicEnabled = m_gameSettings ? m_gameSettings->musicEnabled() : SoundManager::musicEnabled();
    const bool effectsEnabled = m_gameSettings ? m_gameSettings->effectsEnabled() : SoundManager::effectsEnabled();
    const bool buttonSoundEnabled = m_gameSettings ? m_gameSettings->buttonSoundEnabled() : SoundManager::buttonSoundEnabled();

    makeSettingsIconButton(QPointF(SceneWidth / 2.0 - 70, 246), ":/images/settings_sound_off.png", ActionVolumeDown, "降低音量");
    makeSettingsLabel(QPointF(SceneWidth / 2.0 + 24, 263),
                      QString("%1%").arg(qRound(masterVolume * 100)), 20);
    makeSettingsIconButton(QPointF(SceneWidth / 2.0 + 150, 246), ":/images/settings_sound_on.png", ActionVolumeUp, "提高音量");

    makeSettingsLabel(QPointF(SceneWidth / 2.0 - 220, 340), "背景音乐", 20);
    makeSettingsIconButton(QPointF(SceneWidth / 2.0 + 30, 322),
                           musicEnabled ? ":/images/settings_music_on.png" : ":/images/settings_music_off.png",
                           ActionToggleMusic,
                           "背景音乐");

    makeSettingsLabel(QPointF(SceneWidth / 2.0 - 220, 420), "游戏音效", 20);
    makeSettingsIconButton(QPointF(SceneWidth / 2.0 + 30, 402),
                           effectsEnabled ? ":/images/settings_sound_on.png" : ":/images/settings_sound_off.png",
                           ActionToggleEffects,
                           "游戏音效");

    makeSettingsLabel(QPointF(SceneWidth / 2.0 - 220, 500), "按键声音", 20);
    makeSettingsIconButton(QPointF(SceneWidth / 2.0 + 30, 482),
                           buttonSoundEnabled ? ":/images/settings_button_on.png" : ":/images/settings_button_off.png",
                           ActionToggleButtonSound,
                           "按键声音");
}

void GameView::hideSettingsMenu()
{
    for (QGraphicsItem *item : m_settingsItems) {
        if (!item) {
            continue;
        }
        m_scene->removeItem(item);
        delete item;
    }
    m_settingsItems.clear();
    m_settingsMenuVisible = false;
}

void GameView::rebuildSettingsMenu()
{
    if (!m_settingsMenuVisible) {
        return;
    }
    showSettingsMenu();
}

void GameView::restartLevel()
{
    hideBuildMenu();
    SoundManager::playMenuClose();
    setupLevel3();
    showMessage("第三关已重新开始。");
}

void GameView::buildTowerAt(int slotIndex)
{
    buildTowerAt(slotIndex, ActionBuildArcher);
}

void GameView::buildTowerAt(int slotIndex, int towerKind)
{
    if (slotIndex < 0 || slotIndex >= m_slots.size()) {
        return;
    }

    TowerSlot &slot = m_slots[slotIndex];
    if (!slot.tower.isNull()) {
        selectTower(slot.tower);
        return;
    }

    int cost = ArcherBuildCost;
    QString towerName = "箭塔";
    BaseTower *tower = nullptr;

    switch (towerKind) {
    case ActionBuildMage:
        cost = MageBuildCost;
        towerName = "法师塔";
        break;
    case ActionBuildArtillery:
        cost = ArtilleryBuildCost;
        towerName = "炮塔";
        break;
    case ActionBuildBarracks:
        cost = BarracksBuildCost;
        towerName = "兵营";
        break;
    case ActionBuildArcher:
    default:
        cost = ArcherBuildCost;
        towerName = "箭塔";
        break;
    }

    if (m_gold < cost) {
        showMessage(QString("金币不足：建造%1需要 %2 金币。").arg(towerName).arg(cost));
        return;
    }

    m_gold -= cost;
    switch (towerKind) {
    case ActionBuildMage:
        tower = new MageTowerLv1();
        break;
    case ActionBuildArtillery:
        tower = new ArtilleryTowerLv1();
        break;
    case ActionBuildBarracks:
        tower = new BarracksTowerLv1();
        break;
    case ActionBuildArcher:
    default:
        tower = new ArcherTowerLv1();
        break;
    }

    hideBuildMenu();
    tower->setZValue(20);
    tower->setBasePosition(slot.pos);
    connect(tower, &BaseTower::clicked, this, &GameView::onTowerClicked);
    m_scene->addItem(tower);

    slot.tower = tower;
    if (slot.item) {
        slot.item->hide();
    }
    if (slot.holderItem) {
        slot.holderItem->hide();
    }
    selectTower(tower);
    updateHud();
    showMessage(QString("建造%1，消耗 %2 金币。").arg(towerName).arg(cost));
}

QGraphicsPixmapItem *GameView::makeBuildButton(const QPointF &pos,
                                               const QPixmap &icon,
                                               int action,
                                               int cost,
                                               const QString &tip)
{
    QPixmap buttonPixmap = guiFrame(1065, 314, 56, 52);
    if (buttonPixmap.isNull()) {
        buttonPixmap = QPixmap(64, 58);
        buttonPixmap.fill(QColor(54, 42, 28, 235));
    }

    QGraphicsPixmapItem *button = m_scene->addPixmap(buttonPixmap);
    button->setPos(pos);
    button->setZValue(208);
    button->setData(ActionDataRole, action);
    button->setToolTip(tip);
    m_buildMenuItems.append(button);

    if (!icon.isNull()) {
        const QPixmap scaledIcon = icon.scaled(46, 38, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        QGraphicsPixmapItem *iconItem = new QGraphicsPixmapItem(scaledIcon, button);
        iconItem->setPos((buttonPixmap.width() - scaledIcon.width()) / 2.0,
                         4 + (36 - scaledIcon.height()) / 2.0);
        iconItem->setZValue(209);
        iconItem->setData(ActionDataRole, action);
    }

    QGraphicsSimpleTextItem *costText = m_scene->addSimpleText(QString::number(cost), QFont("Arial", 9, QFont::Bold));
    costText->setBrush(QBrush(QColor(255, 230, 95)));
    costText->setParentItem(button);
    costText->setPos((buttonPixmap.width() - costText->boundingRect().width()) / 2.0,
                     buttonPixmap.height() - 17);
    costText->setZValue(209);
    costText->setData(ActionDataRole, action);

    return button;
}

void GameView::showBuildMenu(int slotIndex)
{
    if (slotIndex < 0 || slotIndex >= m_slots.size()) {
        return;
    }

    TowerSlot &slot = m_slots[slotIndex];
    if (!slot.tower.isNull()) {
        hideBuildMenu();
        selectTower(slot.tower);
        return;
    }

    clearSelectedTower();
    hideBuildMenu();
    m_buildMenuSlotIndex = slotIndex;

    QPixmap ringPixmap = guiFrame(0, 245, 242, 242).scaled(136, 136, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    if (!ringPixmap.isNull()) {
        QGraphicsPixmapItem *ring = m_scene->addPixmap(ringPixmap);
        ring->setPos(slot.pos.x() - ringPixmap.width() / 2.0,
                     slot.pos.y() - ringPixmap.height() / 2.0);
        ring->setZValue(207);
        m_buildMenuItems.append(ring);
    }

    const QSizeF buttonSize(56, 52);
    auto clampedPos = [buttonSize](const QPointF &center) {
        return QPointF(qBound<qreal>(8, center.x() - buttonSize.width() / 2.0, SceneWidth - buttonSize.width() - 8),
                       qBound<qreal>(84, center.y() - buttonSize.height() / 2.0, SceneHeight - buttonSize.height() - 8));
    };

    const qreal r = 70.0;
    makeBuildButton(clampedPos(QPointF(slot.pos.x(), slot.pos.y() - r)),
                    QPixmap(":/images/archer0.png"),
                    ActionBuildArcher,
                    ArcherBuildCost,
                    QString("建造箭塔"));
    makeBuildButton(clampedPos(QPointF(slot.pos.x() + r, slot.pos.y())),
                    QPixmap(":/images/mage0.png"),
                    ActionBuildMage,
                    MageBuildCost,
                    QString("建造法师塔"));
    makeBuildButton(clampedPos(QPointF(slot.pos.x(), slot.pos.y() + r)),
                    QPixmap(":/images/artillery0.png"),
                    ActionBuildArtillery,
                    ArtilleryBuildCost,
                    QString("建造炮塔"));
    makeBuildButton(clampedPos(QPointF(slot.pos.x() - r, slot.pos.y())),
                    QPixmap(":/images/barracks0.png"),
                    ActionBuildBarracks,
                    BarracksBuildCost,
                    QString("建造兵营"));
}

void GameView::hideBuildMenu()
{
    for (QGraphicsItem *item : m_buildMenuItems) {
        if (!item) {
            continue;
        }
        if (item->scene()) {
            item->scene()->removeItem(item);
        }
        delete item;
    }
    m_buildMenuItems.clear();
    m_buildMenuSlotIndex = -1;
}

void GameView::onTowerClicked(BaseTower *tower)
{
    selectTower(tower);
}

void GameView::selectTower(BaseTower *tower)
{
    hideBuildMenu();

    if (m_selectedTower && m_selectedTower != tower) {
        m_selectedTower->setSelectedForGame(false);
    }

    m_selectedTower = tower;
    if (m_selectedTower) {
        m_selectedTower->setSelectedForGame(true);
        positionTowerActionButtons();
        if (m_towerMenuRing) {
            m_towerMenuRing->show();
        }
        m_sellButton->show();
        if (m_towerNextWaveButton) {
            m_towerNextWaveButton->setVisible(m_waitingForNextWave);
        }
        if (m_selectedTower->level() >= 3) {
            m_upgradeButton->hide();
            showMessage("攻击范围已显示。这座塔已经满级。");
        } else {
            m_upgradeButton->show();
            showMessage(QString("攻击范围已显示。升级费用：%1。").arg(m_selectedTower->updateMoney()));
        }
    }
}

void GameView::clearSelectedTower()
{
    if (!m_selectedTower) {
        return;
    }

    m_selectedTower->setSelectedForGame(false);
    m_selectedTower.clear();
    if (m_towerMenuRing) {
        m_towerMenuRing->hide();
    }
    m_upgradeButton->hide();
    m_sellButton->hide();
    if (m_towerNextWaveButton) {
        m_towerNextWaveButton->hide();
    }
}

void GameView::positionTowerActionButtons()
{
    if (!m_selectedTower || !m_upgradeButton || !m_sellButton || !m_towerMenuRing || !m_towerNextWaveButton) {
        return;
    }

    const QPointF center = m_selectedTower->basePosition();
    const QRectF ringRect = m_towerMenuRing->boundingRect();
    m_towerMenuRing->setPos(center.x() - ringRect.width() / 2.0,
                            center.y() - ringRect.height() / 2.0);

    const QSizeF buttonSize = m_upgradeButton->boundingRect().size();
    auto clampedButtonPos = [buttonSize](const QPointF &buttonCenter) {
        return QPointF(qBound<qreal>(8, buttonCenter.x() - buttonSize.width() / 2.0, SceneWidth - buttonSize.width() - 8),
                       qBound<qreal>(84, buttonCenter.y() - buttonSize.height() / 2.0, SceneHeight - buttonSize.height() - 8));
    };

    const qreal radius = 78.0;
    QPointF upgradeCenter(center.x(), center.y() - radius);
    QPointF sellCenter(center.x(), center.y() + radius);
    QPointF waveCenter(center.x() + radius, center.y());
    if (center.y() - radius < 84) {
        upgradeCenter = QPointF(center.x() - radius, center.y());
        sellCenter = QPointF(center.x() + radius, center.y());
        waveCenter = QPointF(center.x(), center.y() + radius);
    } else if (center.y() + radius > SceneHeight - 28) {
        upgradeCenter = QPointF(center.x() - radius, center.y());
        sellCenter = QPointF(center.x() + radius, center.y());
        waveCenter = QPointF(center.x(), center.y() - radius);
    } else if (center.x() + radius > SceneWidth - 28) {
        waveCenter = QPointF(center.x() - radius, center.y());
    } else if (center.x() - radius < 28) {
        waveCenter = QPointF(center.x() + radius, center.y());
    }

    const bool canUpgrade = m_selectedTower->level() < 3;

    if (!canUpgrade) {
        m_sellButton->setPos(clampedButtonPos(sellCenter));
    } else {
        m_upgradeButton->setPos(clampedButtonPos(upgradeCenter));
        m_sellButton->setPos(clampedButtonPos(sellCenter));
    }
    m_towerNextWaveButton->setPos(clampedButtonPos(waveCenter));
}

void GameView::upgradeSelectedTower()
{
    if (!m_selectedTower) {
        showMessage("请先点击一座塔。");
        return;
    }

    if (m_selectedTower->level() >= 3) {
        showMessage("这座塔已经满级，不能继续升级。");
        return;
    }

    const int cost = m_selectedTower->updateMoney();
    if (m_gold < cost) {
        showMessage(QString("金币不足：升级需要 %1 金币。").arg(cost));
        return;
    }

    m_gold -= cost;
    m_selectedTower->updateTower();
    m_selectedTower->setSelectedForGame(true);
    positionTowerActionButtons();
    if (m_selectedTower->level() >= 3) {
        m_upgradeButton->hide();
    }
    SoundManager::playTowerUpgrade();
    updateHud();
    showMessage(QString("升级成功，消耗 %1 金币。").arg(cost));
}

void GameView::sellSelectedTower()
{
    if (!m_selectedTower) {
        showMessage("请先点击要删除的塔。");
        return;
    }

    for (TowerSlot &slot : m_slots) {
        if (slot.tower == m_selectedTower) {
            slot.tower.clear();
            if (slot.item) {
                slot.item->show();
            }
            if (slot.holderItem) {
                slot.holderItem->show();
            }
            break;
        }
    }

    BaseTower *tower = m_selectedTower;
    clearSelectedTower();
    m_scene->removeItem(tower);
    tower->deleteLater();

    const int refund = qMax(1, tower->buildMoney() / 2);
    m_gold += refund;
    SoundManager::playTowerSell();
    updateHud();
    showMessage(QString("已删除防御塔，返还 %1 金币。").arg(refund));
}

void GameView::startNextWave(bool manualSkip)
{
    if (m_paused) {
        showMessage("暂停中不能开始下一波。");
        return;
    }

    if (manualSkip && !m_waitingForNextWave) {
        showMessage("当前波次正在进行，下一波准备好后才能提前召唤。");
        return;
    }

    if (m_currentWave + 1 >= m_waves.size()) {
        showMessage("已经没有下一波了。");
        return;
    }

    if (manualSkip) {
        m_gold += m_nextWaveBonus;
        SoundManager::playCash();
        SoundManager::playNextWave();
    }

    m_nextWaveTimer.stop();
    m_waitingForNextWave = false;
    setNextWavePromptVisible(false);

    ++m_currentWave;
    m_spawnedInWave = 0;
    updateHud();
    showMessage(QString("第 %1 波开始%2。")
                    .arg(m_currentWave + 1)
                    .arg(manualSkip ? QString("，奖励 %1 金币").arg(m_nextWaveBonus) : QString()));

    m_spawnTimer.start(m_waves[m_currentWave].intervalMs);
    spawnNextEnemy();
}

void GameView::onNextWaveTimerTimeout()
{
    startNextWave(false);
}

void GameView::scheduleNextWave()
{
    if (m_currentWave + 1 >= m_waves.size()) {
        m_waitingForNextWave = false;
        setNextWavePromptVisible(false);
        return;
    }

    m_waitingForNextWave = true;
    setNextWavePromptVisible(true);
    m_nextWaveTimer.start(m_currentWave < 0 ? FirstWaveDelayMs : NextWaveDelayMs);
    SoundManager::playNextWave();
}

void GameView::setNextWavePromptVisible(bool visible)
{
    if (m_nextWaveButton) {
        m_nextWaveButton->setVisible(visible);
    }
    if (m_towerNextWaveButton) {
        m_towerNextWaveButton->setVisible(visible && !m_selectedTower.isNull());
        if (visible && !m_selectedTower.isNull()) {
            positionTowerActionButtons();
        }
    }
    if (m_nextWaveCoin) {
        m_nextWaveCoin->setVisible(visible);
    }
    if (visible && !m_nextWaveCoinFrames.isEmpty() && !m_nextWaveAnimTimer.isActive() && !m_paused) {
        m_nextWaveAnimTimer.start(80);
    } else if (!visible) {
        m_nextWaveAnimTimer.stop();
    }
}

void GameView::spawnNextEnemy()
{
    if (m_currentWave < 0 || m_currentWave >= m_waves.size()) {
        m_spawnTimer.stop();
        return;
    }

    const WaveConfig &wave = m_waves[m_currentWave];
    if (m_spawnedInWave >= wave.count) {
        m_spawnTimer.stop();
        showMessage(QString("第 %1 波出怪结束。").arg(m_currentWave + 1));
        scheduleNextWave();
        return;
    }

    Wolf *wolf = new Wolf();
    if (!m_paths.isEmpty()) {
        wolf->setPath(m_paths.at(m_spawnedInWave % m_paths.size()));
    }
    wolf->setZValue(10);
    connect(wolf, &BaseEnemy::reachedGoal, this, &GameView::onEnemyReachedGoal);
    connect(wolf, &BaseEnemy::killed, this, &GameView::onEnemyKilled);
    m_scene->addItem(wolf);
    m_enemies.append(wolf);
    ++m_spawnedInWave;
}

void GameView::onEnemyReachedGoal(BaseEnemy *enemy)
{
    cleanupEnemy(enemy);
    --m_lives;
    SoundManager::playLoseLife();
    updateHud();

    if (m_lives <= 0) {
        m_spawnTimer.stop();
        showMessage("国王塔生命耗尽。");
        emit gameLevelFinished(false);
        return;
    }

    showMessage("敌人抵达国王塔，生命 -1。");
}

void GameView::onEnemyKilled(BaseEnemy *enemy)
{
    cleanupEnemy(enemy);
    m_gold += KillReward;
    updateHud();
    checkWin();
}

void GameView::cleanupEnemy(BaseEnemy *enemy)
{
    for (int i = m_enemies.size() - 1; i >= 0; --i) {
        if (m_enemies[i].isNull() || m_enemies[i] == enemy) {
            m_enemies.removeAt(i);
        }
    }
}

void GameView::checkWin()
{
    if (m_currentWave == m_waves.size() - 1
        && m_spawnedInWave >= m_waves[m_currentWave].count
        && m_enemies.isEmpty()) {
        showMessage("第三关胜利！");
        emit gameLevelFinished(true);
    }
}

void GameView::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape)
    {
        emit gameLevelFinished(true);
        return;
    }

    QGraphicsView::keyPressEvent(event);
}
