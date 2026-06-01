#include "game_view.h"
#include "sound_manager.h"


#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    SoundManager::init();

    GameView view;
    view.setWindowTitle("Kingdom Rush Qt");
    view.show();

    return app.exec();
}
