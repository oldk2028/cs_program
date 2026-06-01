import QtQuick
import QtQuick.Controls
import QtMultimedia

Rectangle {
    id: mainMenu
    visible: false
    anchors.fill: parent
    Image {
        id: background
        anchors.fill:parent
        source: "qrc:/images/mainmenu.png"
        z:1
    }
    Image {
        source: "qrc:/images/kr.png"
        opacity: 1.0
        visible: true
        anchors.horizontalCenter: parent.horizontalCenter
        y:300
        fillMode: Image.PreserveAspectCrop
        z:2
    }
    MediaPlayer {
        id: menuBGM
        source: ""
        loops: MediaPlayer.Infinite // 无限循环
        autoPlay: false
    }
    // 按钮列
    Column {
        anchors.horizontalCenter: parent.horizontalCenter // 居中对齐
        z:3
        spacing: 30
        y: 650
        MyButton {
            id: startButton
            text: "   开      始   "
            onClicked: {
                if (gameData.unlocked > gameData.totalLevel) {
                    gameData.unlocked = 1;
                    gameData.curLevel = 0;
                }
                mainStack.push("qrc:/qml/Loading.qml");
            }
        }
        MyButton {
            id: optionButton
            text: "   选      项   "
            onClicked: {
                mainStack.push("qrc:/qml/OptionMenu.qml");
            }
        }
        MyButton {
            text: "   退      出   "
            onClicked: Qt.quit()
        }
    }
}
