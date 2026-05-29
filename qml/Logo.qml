import QtQuick
import QtQuick.Controls
import QtMultimedia
Image {
    id: logo
    source: "qrc:/images/logo.png"
    opacity: 1.0
    anchors.fill: parent
    fillMode: Image.PreserveAspectCrop
    SoundEffect {
        id: game_start
        source: ""
    }
    Timer {
        interval: 2000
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
            mainStack.replace("qrc:/qml/GameStart.qml")
        }
    }
    
}