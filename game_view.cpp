#include "game_view.h"
#include "wolf.h"

#include "archer_tower_lv1.h"
#include "mage_tower_lv1.h"
#include "artillery_tower_lv1.h"
#include "barracks_tower_lv1.h"


#include <QGraphicsScene>
#include <QGraphicsPathItem>
#include <QPainterPath>
#include <QTimer>
#include <QPen>
#include <QBrush>
#include <QColor>
#include <QPainter>

GameView::GameView(QWidget *parent)
    : QGraphicsView(parent),
    m_scene(new QGraphicsScene(this)),
    m_spawnTimer(new QTimer(this))
{
    m_scene->setSceneRect(0, 0, 960, 540);
    m_scene->setBackgroundBrush(QBrush(QColor(80, 130, 80)));

    setScene(m_scene);
    setFixedSize(960, 540);

    setRenderHint(QPainter::Antialiasing);
    setRenderHint(QPainter::SmoothPixmapTransform);

    initTestPath();
    drawTestPath();

    //测试塔
    ArcherTowerLv1 *tower = new ArcherTowerLv1();
    tower->setPos(430, 250);
    m_scene->addItem(tower);

    MageTowerLv1 *mageTower = new MageTowerLv1();
    mageTower->setPos(560, 250);
    m_scene->addItem(mageTower);

    ArtilleryTowerLv1 *artilleryTower = new ArtilleryTowerLv1();
    artilleryTower->setPos(300, 250);
    m_scene->addItem(artilleryTower);

    BarracksTowerLv1 *barracksTower = new BarracksTowerLv1();
    barracksTower->setPos(430, 330);
    m_scene->addItem(barracksTower);

    //启动先刷一组
    spawnWolfPair();

    //之后每2秒刷一组，每组2只
    connect(m_spawnTimer, &QTimer::timeout, this, &GameView::spawnWolfPair);
    m_spawnTimer->start(2000);
}

void GameView::initTestPath()
{
    m_testPath = {
        QPointF(120, 160),
        QPointF(760, 160),
        QPointF(760, 390),
        QPointF(120, 390)
    };
}

void GameView::drawTestPath()
{
    if (m_testPath.isEmpty()) {
        return;
    }

    QPainterPath roadPath;
    roadPath.moveTo(m_testPath.first());

    for (int i = 1; i < m_testPath.size(); ++i) {
        roadPath.lineTo(m_testPath[i]);
    }

    roadPath.closeSubpath();

    QGraphicsPathItem *road = m_scene->addPath(
        roadPath,
        QPen(QColor(150, 110, 70), 42, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin)
        );

    road->setZValue(-10);
}

void GameView::spawnWolfPair()
{
    //第一只马上生成
    spawnSingleWolf();

    //第二只晚一点生成，形成“一前一后”的间距
    QTimer::singleShot(350, this, &GameView::spawnSingleWolf);
}

void GameView::spawnSingleWolf()
{
    if (m_testPath.isEmpty()) {
        return;
    }

    Wolf *wolf = new Wolf();
    wolf->setPath(m_testPath);
    wolf->setZValue(10);

    m_scene->addItem(wolf);
}

