import QtQuick
import QtQuick.Controls
import QtMultimedia
Rectangle {
    id: game
    visible: true
    anchors.fill: parent
    Column {
        Button {
            text: "返回"
            onClicked: stackView.push("MainMenu.qml")
        }
    }
}