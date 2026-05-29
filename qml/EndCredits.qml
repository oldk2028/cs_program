import QtQuick
import QtQuick.Controls
import QtMultimedia
Rectangle {
    color: "green"
    anchors.fill: parent
    Timer {
        interval: 2000
        running: true
        onTriggered: {
            mainStack.clear()
            mainStack.push("qrc:/qml/MainMenu.qml")
        }
    }
}