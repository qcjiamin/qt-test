import QtQuick
import Store 1.0

Window {
    width: 640
    height: 480
    visible: true
    title: "Pinwheel"

    // 相当于EventEmitter.on, 监听store,接收者为qml的组件
    Connections {
        target: UIStore
        function onBtnTextChanged() {
            btnRoot.color = 'red'
        }
    }


    // 自定义按钮
    Rectangle {
        id: btnRoot
        width: 120
        height: 50
        radius: 8
        color: "blue"
        // 定义按钮的文字
        // property string text: "Button"
        // 定义信号，即定义自身有点击事件
        signal clicked()
        onClicked: {
            UIStore.btnText = 'clicked'
            // UIStore.doOtherThing()
        }

        Text {
            anchors.centerIn: parent
            text: UIStore.realText
            color: "white"
        }

        MouseArea {
            anchors.fill: parent
            onClicked: btnRoot.clicked()
        }
    }



    // Image {
    //     id: root
    //     anchors.fill: parent
    //     source: "images/background.png"

    //     Image {
    //         id: pole
    //         anchors.horizontalCenter: parent.horizontalCenter
    //         anchors.bottom: parent.bottom
    //         source: "images/pole.png"
    //     }

    //     Image {
    //         id: wheel
    //         anchors.centerIn: parent // 注意：是 parent，而不是 parent.Center
    //         source: "images/pinwheel.png"
    //         Behavior on rotation {
    //             NumberAnimation {
    //                 duration: 250
    //             }
    //         }
    //     }
    // }
    // MouseArea {
    //     anchors.fill: parent
    //     onClicked: wheel.rotation += 90
    // }
}
