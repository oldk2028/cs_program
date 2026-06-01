import QtQuick
import QtQuick.Controls
import QtMultimedia
Rectangle {
    id: logo
    opacity: 1.0
    anchors.fill: parent
    color: "black"
    Image {
        id: ironhide
        anchors.centerIn: parent
        source: "qrc:/images/logo.png"
    }
    SoundEffect {
        id: game_start
        source: ""
    }
    Timer {
        interval: 1000
        running: true
        onTriggered: {
            logoFadeOut.start();
        }
    }
    NumberAnimation {
        id: logoFadeOut
        property: "opacity"
        target: logo
        to: 0.0
        duration: 1000
        running: false
        onFinished: {
            mainStack.replace("qrc:/qml/MainMenu.qml")
        }
    }
    
}