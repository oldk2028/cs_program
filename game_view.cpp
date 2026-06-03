#include "game_view.h"
#include "archer_tower_lv1.h"
#include "wolf.h"
#include "dropareapixmapitem.h"
#include <QGraphicsScene>
#include <QBrush>
#include <QColor>
#include <QPainter>
#include <QGraphicsPathItem>
#include <QPen>
#include <QKeyEvent>
GameView::GameView(QWidget *parent)
    : QGraphicsView(parent),
    m_scene(new QGraphicsScene(this))
{
    m_scene->setSceneRect(0, 0, 960, 540);
    m_scene->setBackgroundBrush(QBrush(QColor(80, 130, 80)));

    setScene(m_scene);
    setFixedSize(960, 540);

    setRenderHint(QPainter::Antialiasing);
    setRenderHint(QPainter::SmoothPixmapTransform);

    // 环形测试道路：右、下、左、上，方便观察 Wolf 四方向动画
    QVector<QPointF> testPath = {
        QPointF(120, 160),
        QPointF(760, 160),
        QPointF(760, 390),
        QPointF(120, 390),
        QPointF(120, 160)
    };

    QPainterPath roadPath;
    roadPath.moveTo(testPath[0]);
    for (int i = 1; i < testPath.size(); ++i) {
        roadPath.lineTo(testPath[i]);
    }

    QGraphicsPathItem *road = m_scene->addPath(
        roadPath,
        QPen(QColor(150, 110, 70), 40, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin)
        );
    road->setZValue(-10);

    ArcherTowerLv1 *tower = new ArcherTowerLv1();
    tower->setPos(430, 250);
    m_scene->addItem(tower);

    Wolf *wolf = new Wolf();

    QVector<QPointF> path = {
        QPointF(120, 160),
        QPointF(760, 160),
        QPointF(760, 420),
        QPointF(120, 420)
    };
    wolf->setPath(path);
    m_scene->addItem(wolf);


    QPixmap normalPix(":/images/droparea.png");
    QPixmap hoverPix(":/images/hovereddroparea.png");
    DropAreaPixmapItem *test1 = new DropAreaPixmapItem(normalPix,hoverPix,m_scene);
    test1->setPos(200, 150);    // 设置图片在场景中的位置
    QGraphicsRectItem* a= new QGraphicsRectItem(250,180,200,150);
    a->setBrush(QColor(0, 255, 0, 80));
    m_scene->addItem(a);

    m_scene->addItem(test1);
    DropAreaPixmapItem *test2 = new DropAreaPixmapItem(normalPix,hoverPix,m_scene);
    test2->setPos(700, 350);      // 设置图片在场景中的位置
    m_scene->addItem(test2);
}



void GameView::loadLevel(int levelId)
{
    // 清空旧场景
    // m_scene->clear();

    // 根据 levelId 加载不同的敌人/塔/路径配置
    // 例如：switch(levelId) { case 1: ... case 2: ... }
}

// 添加按键处理（ESC 返回菜单）
void GameView::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape)
    {
        emit gameLevelFinished(true);
    }
}

// // 添加游戏胜利/失败检测
// void GameView::checkGameState()
// {
//     if (allEnemiesDefeated())
//     {
//         emit gameLevelFinished(true); // 胜利
//     }
//     else if (baseHealthZero())
//     {
//         emit gameLevelFinished(false); // 失败
//     }
// }

// bool GameView::allEnemiesDefeated()
// {
//     // 遍历场景的所有敌人，检查是否全死
//     return true
// }

// bool GameView::baseHealthZero()
// {
//     // 检查基地血量是否 <= 0
//     return false;
// }