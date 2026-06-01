#ifndef GAME_VIEW_H
#define GAME_VIEW_H

#include <QGraphicsView>
#include <QVector>
#include <QPointF>

class QGraphicsScene;
class QTimer;

class GameView : public QGraphicsView
{
    Q_OBJECT

public:
    explicit GameView(QWidget *parent = nullptr);

private slots:
    void spawnWolfPair();
    void spawnSingleWolf();

private:
    void initTestPath();
    void drawTestPath();

private:
    QGraphicsScene *m_scene;
    QTimer *m_spawnTimer;

    QVector<QPointF> m_testPath; //环形测试道路
};

#endif // GAME_VIEW_H
