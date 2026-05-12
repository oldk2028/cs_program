import QtQuick
import QtMultimedia
import QtQuick.Controls
Image {
    id: logo
    source: "images/logo.png"
    opacity: 1.0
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
            stackView.push("MainMenu.qml")
        }
    }
}