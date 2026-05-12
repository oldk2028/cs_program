import QtQuick
import QtQuick.Controls
import QtMultimedia

Window {
    visible: true
    width: Screen.width
    height: Screen.height

    flags: Qt.FramelessWindowHint
    title: qsTr("GameName")
    
    StackView {
        id: stackView
        anchors.fill: parent
        initialItem: GameStart { } // 启动后首先显示主界面
    }

    // 辅助函数，供子页面调用全局跳转
    // 也可以使用信号/槽，但这里简单提供一个全局对象
    // property var globalPageSwitcher: ({
    //                                       goToStart:function() { stackView.push("GameStart.qml") },  
    //                                       goToMain: function() { stackView.push("MainPage.qml") },
    //                                       goToMenu: function() { stackView.push("MenuPage.qml") },
    //                                       goToGame: function() { stackView.push("GamePage.qml") },
    //                                       goBack: function() { stackView.pop() },
    //                                       clearAndGoToMain: function() { stackView.replace("MainPage.qml") }
    //                                   })
}
