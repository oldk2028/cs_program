import QtQuick
import QtQuick.Controls
import QtMultimedia
Page {
    id: options
    visible: true
    anchors.fill: parent
    title :qsTr("选项")
    Column {
        Button {
            text: "返回"
            onClicked: stackView.push("MainMenu.qml")
        }
    }
}