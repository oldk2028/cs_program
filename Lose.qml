import QtQuick
import QtQuick.Controls
Rectangle {
    anchors.fill: parent
    Text {
        x:400
        y:400
        font.pixelSize: 30
        text: "lose"
    }
    Timer {
        running: true
        interval: 1000
        onTriggered: endLose.enabled = true
    }
    MouseArea {
        id: endLose
        anchors.fill: parent
        enabled: false
        onClicked: {
            mainStack.pop()
        }
    }
}