import QtQuick
import QtQuick.Controls
import QtMultimedia
import QtCore
Page {
    id: chooseLevels
    anchors.fill: parent
    focus: true
    property var levels: ["0-1",
                          "1-1", "1-2", "1-3", "1-4", "1-5",
                          "2-1", "2-2", "2-3", "2-4", "2-5",
                          "3-1", "3-2", "3-3", "3-4", "3-5" ]                                                       
    property int totalLevels: 15
    Settings {
        id: levelSettings
        category: "levelData"
        property int curLevel: 0
        property int unlocked: 15
    }
    Component.onCompleted: { }
    property var maps: [
        "images/map1",
        "images/map2",
        "images/map3"
    ] //地图图片地址
    property var levelsPositions: [
        { x: 10000, y: 10000 },
        { x: 100, y: 150 },
        { x: 300, y: 200 },
        { x: 500, y: 180 },
        { x: 700, y: 220 },
        { x: 900, y: 160 },
        { x: 100, y: 150 },
        { x: 300, y: 200 },
        { x: 500, y: 180 },
        { x: 700, y: 220 },
        { x: 900, y: 160 },
        { x: 100, y: 150 },
        { x: 300, y: 200 },
        { x: 500, y: 180 },
        { x: 700, y: 220 },
        { x: 900, y: 160 }
    ] //关卡图标位置
    MyButton {
        x: 100
        y: 50
        text: "   返      回   "
        onClicked: mainStack.pop()
        z: 3
    }
    Keys.onPressed: (event) => {
        if (event.key === Qt.Key_A) {
            if (levelSettings.curLevel > 0) {
                levelSettings.curLevel -= 1;
            }
            event.accepted = true;
        } 
        else if (event.key === Qt.Key_D) {
            if (levelSettings.curLevel < totalLevels && levelSettings.curLevel < levelSettings.unlocked) {
                levelSettings.curLevel += 1;
            }
            event.accepted = true;
        }
    }
    Image {
        source: maps[levelSettings.curLevel <=0 ?
        0 : Math.floor((levelSettings.curLevel-1)/5)]
        anchors.fill: parent
        fillMode: Image.PreserveAspectCrop
    }
    Text {
        font.pixelSize: 50
        text: levels[levelSettings.curLevel]
        x: levelsPositions[levelSettings.curLevel].x
        y: levelsPositions[levelSettings.curLevel].y
        
    }
}