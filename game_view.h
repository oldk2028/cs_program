#ifndef GAME_VIEW_H
#define GAME_VIEW_H

#include <QGraphicsView>

class QGraphicsScene;

class GameView : public QGraphicsView
{
    Q_OBJECT
public:
    void loadLevel(int levelId); // 根据关卡ID加载不同的关卡
    void keyPressEvent(QKeyEvent *event) override;
signals:
    void gameLevelFinished(bool won); // 游戏结束信号（胜利/失败）
public:
    explicit GameView(QWidget *parent = nullptr);

private:
    QGraphicsScene *m_scene; // 游戏场景，塔、敌人、箭
};

#endif // GAME_VIEW_H
