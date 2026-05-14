cmake_minimum_required(VERSION 3.16)

project(test VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick QuickControls2)

qt_standard_project_setup(REQUIRES 6.10)

qt_add_executable(apptest
    main.cpp
    Data.h
    Data.cpp
)

qt_add_qml_module(apptest
    URI test
    QML_FILES
        Main.qml
        Game.qml
        GameStart.qml
        Logo.qml
        MainMenu.qml
        OptionMenu.qml
        MyButton.qml
        GameEnd.qml
        ChooseLevel.qml
        Win.qml
        Lose.qml
        EndCredits.qml
    RESOURCES 
        images/oldk.png
        images/logo.png
        images/menu.png
        images/map1.png
        images/map2.png
        images/map3.png
)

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
    PRIVATE Qt6::Quick
            Qt6::QuickControls2
)

install(TARGETS apptest
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
