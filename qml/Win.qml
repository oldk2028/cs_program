import QtQuick
import QtQuick.Controls
Rectangle {
    id: winPage
    anchors.fill: parent
    Text {
        x: 400
        y: 400
        font.pixelSize: 30
        text: "win"
    }
    Timer {
        running: true
        interval: 1000
        onTriggered: endWin.enabled = true
    }
    MouseArea {
        id: endWin
        anchors.fill: parent
        enabled: false
        onClicked: {
            if (gameData.curLevel === gameData.totalLevel) {
                mainStack.replace("qrc:/qml/GameEnd.qml");
            } else {
                if (gameData.curLevel === gameData.unlocked) {
                    gameData.unlocked += 1;
                    gameData.curLevel += 1;
                }
                else {
                    gameData.curLevel = gameData.unlocked
                }
                mainStack.pop();
            }
        }
    }
}
