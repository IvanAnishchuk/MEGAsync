import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Effects

import common 1.0

import components.images 1.0

Popup {
    id: root

    property alias allChecked: content.allChecked
    property alias validPassword: content.validPassword

    property string password: ""

    focus: false
    closePolicy: Popup.NoAutoClose

    background: Item {
        width: content.width + tip.width
        height: content.height

        MultiEffect {
            id: shadow

            anchors.fill: parent
            source: mainRow
            shadowEnabled: true
            shadowColor: "#44000000"
            // Qt5 radius was in pixels; MultiEffect normalises it against blurMax.
            blurMax: 32
            shadowBlur: 0.5
        }
    }

    contentItem: Item {
        anchors.top: parent.top
        anchors.left: parent.left
        width: content.width + tip.width
        height: content.height

        Row {
            id: mainRow

            anchors.fill: parent

            PasswordInfoContent {
                id: content

                password: root.password
            }

            SvgImage {
                id: tip

                anchors.verticalCenter: parent.verticalCenter
                source: Images.tip
                sourceSize: Qt.size(12, 48)
            }
        }
    }

}
