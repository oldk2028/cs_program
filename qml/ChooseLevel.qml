import QtQuick
import QtQuick.Controls
import QtMultimedia
import QtCore

Page {
    id: chooseLevels
    anchors.fill: parent
    focus: true
    property var levels: [
        {idx: 0, name:"1-1", x: 200, y: 350},
        {idx: 1, name:"1-2", x: 400, y: 550},
        {idx: 2, name:"1-3", x: 750, y: 550},
        {idx: 3, name:"1-4", x: 900, y: 350},
        {idx: 4, name:"1-5", x: 1100, y: 450},
    ]

    Repeater {
        model: levels
        delegate: Rectangle {
            id:level
            height: 80
            width: 70
            x: modelData.x
            y: modelData.y
            color:"transparent"
            // color: "red"
            Image {
                anchors.fill: parent
                source: gameData.unlocked<=modelData.idx ? "qrc:/images/locked.png" : (levelArea.containsMouse ? "qrc:/images/lightlevelflag.png" : "qrc:/images/levelflag.png")
            }
            Text {
                id: levelText
                font.pixelSize: 20
                text: modelData.name
                x: level.x + 50
                y: level.y
            }
            MouseArea {
                id: levelArea
                anchors.fill: parent
                hoverEnabled: true
                onEntered: {
                    // console.log(gameData)
                    if (modelData.idx < gameData.unlocked ) {
                        gameData.curLevel = modelData.idx
                    }
                }

                onClicked: {
                    console.log(gameData.unlocked, "  ", gameData.curLevel)
                    if (modelData.idx < gameData.unlocked ) {
                        startGamePopup.open()
                    }
                }
            }
        z:100
        }
    }

    property var maps: ["qrc:/images/map.png", "qrc:/images/map2", "qrc:/images/map3"] //地图图片地址
    MyButton {
        x: 100
        y: 50
        text: "   返      回   "
        onClicked: mainStack.pop()
        z: 3
    }
    Component.onCompleted: {
        gameData.unlocked = 3
        if (gameData.curLevel > gameData.unlocked) {
            gameData.curLevel = gameData.unlocked;
        }
        forceActiveFocus()   // 关键！页面加载完成后主动抢夺焦点
    }
    Image {
        source: maps[gameData.curLevel <= 0 ? 0 : Math.floor((gameData.curLevel - 1) / 5)]
        anchors.fill: parent
        fillMode: Image.PreserveAspectCrop
    }
    Popup {
        id: startGamePopup
        modal: true
        anchors.centerIn: parent
        width: 1000
        height: 400
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
        background: Rectangle { color: "transparent" }
        contentItem: Rectangle {
            color: "transparent"
            Image {
                anchors.fill: parent
                source: "qrc:/images/box.png"
            }
            Text {
                anchors.centerIn: parent
                font.pixelSize: 30
                z:3
                text: levels[gameData.curLevel].name
            }
            MyButton {
                anchors.horizontalCenter: parent.horizontalCenter
                y:300
                text: "   开      始   "
                onClicked: {
                    startGamePopup.close()
                    mainWindow.startGame(gameData.curLevel)
                }
            }
        }
        enter: Transition {
                ParallelAnimation {
                    NumberAnimation { property: "scale"; from: 0.3; to: 1; duration: 250; easing.type: Easing.OutBack }
                    NumberAnimation { property: "opacity"; from: 0; to: 1; duration: 250 }
                }
            }
        exit: Transition {
            ParallelAnimation {
                NumberAnimation { property: "scale"; from: 1; to: 0.3; duration: 100 }
                NumberAnimation { property: "opacity"; from: 1; to: 0; duration: 100 }
            }
        }
    }
}
