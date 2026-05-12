import QtQuick
import QtQuick.Controls
import QtMultimedia
Rectangle {
    id: mainMenu
    visible: true
    anchors.fill: parent
    color:"red"
    Image {
        source: "images/oldk.png"
        opacity: 1.0
        anchors.fill: parent
        fillMode: Image.PreserveAspectCrop
    }
    MediaPlayer {
        id: menuBGM
        source: ""
        loops: MediaPlayer.Infinite // 无限循环
        autoPlay: false
    }
    // 按钮列
    Column {
        anchors.centerIn: parent // 居中对齐
        spacing: 20

        Button {
            text: "开始"
            onClicked: {
                stackView.push("Game.qml")
            }
        }
        Button {
            text: "选项"
            onClicked: stackView.push("OptionMenu.qml")
        }
        Button {
            text: "退出"
            onClicked: Qt.quit()
        }

    }
    // function getStackView() {
    //     var p = parent
    //     while (p && !(p instanceof StackView)) p = p.parent
    //     return p
    // }
}