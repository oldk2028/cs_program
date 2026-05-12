import QtQuick
import QtQuick.Controls
import QtMultimedia

Window {
    visible: true
    width: Screen.width
    height: Screen.height

    flags: Qt.FramelessWindowHint
    title: qsTr("GameName")
    SoundEffect {
        id: game_start
        source: ""
    }
    MediaPlayer {
        id: menuBGM
        source: ""
        loops: MediaPlayer.Infinite // 无限循环
        autoPlay: false
    }
    Item {
        id: rootItem
        anchors.fill: parent

        state: "logo" // 初始状态
        states: [
            State {
                name: "logo"
                PropertyChanges {
                    target: logo
                    opacity: 1.0
                }
                PropertyChanges {
                    target: logo
                    visible: true
                }
                PropertyChanges {
                    target: mainMenu
                    visible: false
                }
            },
            State {
                name: "menu"
                PropertyChanges {
                    target: logo
                    visible: false
                }
                PropertyChanges {
                    target: mainMenu
                    visible: true
                }
            }
        ]

        Image {
            id: logo
            source: "images/logo.png"
            opacity: 1.0

            Timer {
                interval: 2000
                running: true
                onTriggered: {
                    logoFadeOut.start();
                }
            }
            NumberAnimation {
                id: logoFadeOut
                property: "opacity"
                target: logo
                to: 0.0
                duration: 1000
                running: false
                onFinished: {
                    rootItem.state = "menu";
                    menuBGM.play();
                }
            }
        }

        Rectangle {
            id: mainMenu
            visible: false
            anchors.fill: parent
            Image {
                source: "images/oldk.png"
                opacity: 1.0
                visible: true
                anchors.fill: parent
                fillMode: Image.PreserveAspectCrop
            }

            // 按钮列
            Column {
                anchors.centerIn: parent // 居中对齐
                spacing: 20

                Button {
                    text: "开始"
                    onClicked: {
                        console.log("开始");
                        // 游戏逻辑
                    }
                }
                Button {
                    text: "选项"
                    onClicked: console.log("选项")

                }
                Button {
                    text: "退出"
                    onClicked: Qt.quit()
                }
            }
        }
        
    }
}
