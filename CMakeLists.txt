cmake_minimum_required(VERSION 3.16)

project(test VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Quick QuickControls2 Multimedia QuickWidgets)

qt_standard_project_setup(REQUIRES 6.10)

qt_add_executable(apptest
    main.cpp
    Data.h
    Data.cpp
    game_view.h
    game_view.cpp
    archer_tower_lv1.h
    archer_tower_lv1.cpp
    arrow.h
    arrow.cpp
    base_enemy.h
    base_enemy.cpp
    base_tower.h
    base_tower.cpp
    wolf.h
    wolf.cpp
    sound_manager.h
    sound_manager.cpp
    switchhelper.h
    dropareapixmapitem.h
    dropareapixmapitem.cpp
    magic_bolt.h magic_bolt.cpp
    mage_tower_lv1.h mage_tower_lv1.cpp
    bomb.h bomb.cpp
    barracks_tower_lv1.h barracks_tower_lv1.cpp
    barrack_soldier.h barrack_soldier.cpp
    artillery_tower_lv1.h artillery_tower_lv1.cpp
    TODO_list.cpp
    pointselector.cpp

)
qt_add_resources(apptest resources
    PREFIX "/"
    FILES
        qml/Main.qml
        qml/ChooseLevel.qml
        qml/EndCredits.qml
        qml/GameEnd.qml
        qml/GameStart.qml
        qml/Lose.qml
        qml/MainMenu.qml
        qml/Logo.qml
        qml/MyButton.qml
        qml/OptionMenu.qml
        qml/Win.qml
        qml/Loading.qml
        images/oldk.png
        images/levelInfo.png
        images/map2.png
        images/logo.png
        images/map3.png
        images/map1.png
        images/menu.png
        images/kr.png
        images/box.png
        images/goback.png
        images/ig_box_back.png
        images/win1.png
        images/mainmenu.png
        images/archer0.png
        images/archer1.png
        images/artillery0.png
        images/artillery1.png
        images/barracks0.png
        images/barracks1.png
        images/mage0.png
        images/mage1.png
        images/circle.png
        images/commit0.png
        images/commit1.png
        images/upgrade0.png
        images/upgrade1.png
        images/map.png
        images/levelflag.png
        images/lightlevelflag.png
        images/locked.png
        images/droparea.png
        images/loading.png
        images/loadingcircle.png
        images/hovereddroparea.png
        images/range.png
        images/destory.png
        images/archer_tower.png
        images/barracks_tower.png
        images/artillery_tower.png
        images/mage_tower.png
        images/reset.png
        images/target.png
        images/targetoutofrange.png

        assets/enemies_desert-hd.png
        assets/enemies_desert-hd.plist
        assets/towers-hd.png
        assets/towers-hd.plist

        assets/sounds/tower_building.wav
        assets/sounds/archer_ready.wav
        assets/sounds/arrow_release_02.wav
        assets/sounds/arrow_hit_02.wav
        assets/sounds/mage_ready.wav
        assets/sounds/mage_shot.wav
        assets/sounds/artillery_ready.wav
        assets/sounds/sound_bomb.wav
        assets/sounds/barrack_ready.wav
        assets/sounds/tower_open_door.wav
        assets/sounds/soldiers_fighting.wav
)

# 必须链接到你的可执行文件
target_sources(apptest PRIVATE ${resources})
# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(apptest PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.apptest
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(apptest
    PRIVATE Qt6::Core
            Qt6::Gui
            Qt6::Widgets
            Qt6::Quick
            Qt6::QuickControls2
            Qt6::Multimedia
            Qt6::QuickWidgets
)

install(TARGETS apptest
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
