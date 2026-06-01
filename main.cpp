#include <QApplication>
#include <QWidget>
#include <QStackedLayout>
#include <QVBoxLayout>
#include <QQuickWidget>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QDebug>
#include <QDir>
#include <QQmlContext>
#include "Data.h"
#include "game_view.h"
#include "switchhelper.h"
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    // 需要修改
    QCoreApplication::setOrganizationName("YourCompany");
    QCoreApplication::setOrganizationDomain("yourcompany.com");
    QCoreApplication::setApplicationName("YourGameName");
    QWidget window;
    window.resize(1280, 720);
    QStackedLayout *stackLayout = new QStackedLayout(&window);

    // 1. QML 界面（外围菜单、关卡选择等）
    QQuickWidget *qmlWidget = new QQuickWidget;
    qmlWidget->engine()->rootContext()->setContextProperty("gameData", gameData::instance());
    qmlWidget->setSource(QUrl("qrc:/qml/Main.qml"));
    qmlWidget->setResizeMode(QQuickWidget::SizeRootObjectToView);
    stackLayout->addWidget(qmlWidget); // index 0

    // 2. 游戏关卡界面（QGraphicsView + QGraphicsScene）
    GameView *gameView = new GameView;
    stackLayout->addWidget(gameView); // index 1

    // 3. 设置初始显示外围菜单
    stackLayout->setCurrentIndex(0);
    // 4. 连接 QML 发出的信号，控制切换到游戏
    SwitchHelper helper;
    helper.layout = stackLayout;
    QObject *root = qmlWidget->rootObject();

    QObject::connect(
        root,
        SIGNAL(startGame(int)),
        &helper,
        SLOT(startGame()));

    // 5. 游戏结束返回信号处理
    QObject::connect(gameView, &GameView::gameLevelFinished,
                     &app, [stackLayout, qmlWidget](bool won)
                     {
                        // 调用 QML 函数显示对应的页面
                         if (won) {
                             QMetaObject::invokeMethod(
                                 qmlWidget->rootObject(),
                                 "showWinScreen"
                             );
                         } else {
                             QMetaObject::invokeMethod(
                                 qmlWidget->rootObject(),
                                 "showLoseScreen"
                             );
                         }
                        // 发送信号给 QML 显示 Win/Lose 界面
                        stackLayout->setCurrentIndex(0);
                    });


    window.show();
    return app.exec();
}
