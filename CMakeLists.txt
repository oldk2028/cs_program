cmake_minimum_required(VERSION 3.19)
project(kingdom_rush LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Multimedia LinguistTools)


qt_standard_project_setup()

qt_add_executable(kingdom_rush
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui

    game_view.h game_view.cpp

    base_tower.h base_tower.cpp
    archer_tower_lv1.h archer_tower_lv1.cpp
    mage_tower_lv1.h mage_tower_lv1.cpp

    base_enemy.h base_enemy.cpp
    wolf.h wolf.cpp

    arrow.h arrow.cpp
    magic_bolt.h magic_bolt.cpp

    bomb.h bomb.cpp
    artillery_tower_lv1.h artillery_tower_lv1.cpp

    barrack_soldier.h barrack_soldier.cpp
    barracks_tower_lv1.h barracks_tower_lv1.cpp

    #统一管理游戏短音效
    sound_manager.h sound_manager.cpp
)

qt_add_resources(kingdom_rush "game_assets"
    PREFIX "/"
    FILES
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


qt_add_translations(
    TARGETS kingdom_rush
    TS_FILES kingdom_rush_zh_CN.ts
)

target_compile_definitions(kingdom_rush PRIVATE QT_NO_DEBUG_OUTPUT)

target_link_libraries(kingdom_rush
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Multimedia
)


install(TARGETS kingdom_rush
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET kingdom_rush
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
