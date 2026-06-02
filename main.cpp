#include <QApplication>
#include <QQmlContext>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickWidget>
#include <QStackedLayout>
#include <QTimer>
#include <QWidget>

#include "Data.h"
#include "game_settings.h"
#include "game_view.h"
#include "sound_manager.h"
#include "switchhelper.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;
    window.setFixedSize(1280, 720);

    QStackedLayout *stackLayout = new QStackedLayout(&window);
    stackLayout->setStackingMode(QStackedLayout::StackOne);
    stackLayout->setContentsMargins(0, 0, 0, 0);

    QQuickWidget *menuView = new QQuickWidget;
    menuView->setResizeMode(QQuickWidget::SizeRootObjectToView);
    GameSettings gameSettings;
    menuView->engine()->rootContext()->setContextProperty("gameData", gameData::instance());
    menuView->engine()->rootContext()->setContextProperty("gameSettings", &gameSettings);
    menuView->setSource(QUrl("qrc:/qml/Main.qml"));
    stackLayout->addWidget(menuView);
    SoundManager::startMapMusic();

    GameView *gameView = new GameView;
    gameView->setGameSettings(&gameSettings);
    stackLayout->addWidget(gameView);

    stackLayout->setCurrentWidget(menuView);

    QObject *root = menuView->rootObject();
    SwitchHelper switchHelper;
    switchHelper.layout = stackLayout;
    if (root) {
        QObject::connect(root, SIGNAL(startGame(int)),
                         gameView, SLOT(loadLevel(int)));
        QObject::connect(root, SIGNAL(startGame(int)),
                         &switchHelper, SLOT(startGame()));
    }

    QObject::connect(stackLayout, &QStackedLayout::currentChanged,
                     &window, [gameView](int index) {
                         if (index == 1) {
                             gameView->setFocus();
                         }
                     });

    QObject::connect(gameView, &GameView::returnToMenuRequested,
                     &window, [stackLayout, menuView]() {
                         SoundManager::startMapMusic();
                         stackLayout->setCurrentWidget(menuView);
                         if (QObject *rootObject = menuView->rootObject()) {
                             QMetaObject::invokeMethod(rootObject, "showWorldMap");
                         }
                     });

    QObject::connect(gameView, &GameView::gameLevelFinished,
                     &window, [stackLayout, menuView](bool won) {
                         if (won) {
                             SoundManager::playVictory();
                         } else {
                             SoundManager::playDefeat();
                         }
                         SoundManager::startMapMusic();
                         stackLayout->setCurrentWidget(menuView);
                         if (QObject *rootObject = menuView->rootObject()) {
                             QMetaObject::invokeMethod(rootObject,
                                                       won ? "showWinScreen" : "showLoseScreen");
                         }
                     });

    window.show();
    return app.exec();
}
