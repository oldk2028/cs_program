import QtQuick
import QtQuick.Controls
import QtMultimedia
Rectangle {
    id: game
    Text {
        x:444
        y:444
        font.pixelSize: 30
        text: "Game"
    }
    Timer {
        interval: 2000
        running: true
        onTriggered: {
            mainStack.replace("Win.qml")
        }
    }
}