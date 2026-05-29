import QtQuick
import QtQuick.Controls
import QtMultimedia

Rectangle {
    id: mainMenu
    visible: false
    anchors.fill: parent
    Image {
        source: "qrc:/images/menu.png"
        opacity: 1.0
        visible: true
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
        // anchors.centerIn: parent // 居中对齐
        spacing: 30
        x: 200
        y: 700
        MyButton {
            id: startButton
            text: "   开      始   "
            onClicked: {
                if (gameData.unlocked > gameData.totalLevel) {
                    gameData.unlocked = 1;
                    gameData.curLevel = 0;
                }
                mainStack.push("qrc:/qml/ChooseLevel.qml");
                // 游戏逻辑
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
