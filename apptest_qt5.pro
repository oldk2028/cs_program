QT += core gui widgets qml quick quickwidgets multimedia

CONFIG += c++17
QMAKE_LIBS_OPENGL = -framework OpenGL

TARGET = apptest_qt5
TEMPLATE = app

SOURCES += \
    main.cpp \
    Data.cpp \
    game_view.cpp \
    game_settings.cpp \
    archer_tower_lv1.cpp \
    arrow.cpp \
    base_enemy.cpp \
    base_tower.cpp \
    artillery_tower_lv1.cpp \
    barrack_soldier.cpp \
    barracks_tower_lv1.cpp \
    bomb.cpp \
    dropareapixmapitem.cpp \
    mage_tower_lv1.cpp \
    magic_bolt.cpp \
    wolf.cpp \
    sound_manager.cpp

HEADERS += \
    Data.h \
    game_view.h \
    game_settings.h \
    archer_tower_lv1.h \
    arrow.h \
    base_enemy.h \
    base_tower.h \
    artillery_tower_lv1.h \
    barrack_soldier.h \
    barracks_tower_lv1.h \
    bomb.h \
    dropareapixmapitem.h \
    mage_tower_lv1.h \
    magic_bolt.h \
    wolf.h \
    sound_manager.h \
    switchhelper.h

RESOURCES += resources.qrc
