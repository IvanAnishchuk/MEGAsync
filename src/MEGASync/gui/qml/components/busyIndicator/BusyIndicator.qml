import QtQuick 2.15
import QtQuick.Controls 2.15 as Qml

import common 1.0

import components.images 1.0

Qml.BusyIndicator {
    id: root

    property alias color: iconImage.color
    property alias imageSource: iconImage.source
    property alias imageSize: iconImage.sourceSize

    width: imageSize.width
    height: imageSize.height

    contentItem: SvgImage {
        id: iconImage

        source: Images.loader
        anchors.fill: parent
        anchors.centerIn: parent
        visible: root.visible
    }

    // The ConicalGradient that used to sit here (QtGraphicalEffects, gone in
    // Qt6) faded the arc around the circle. loader.svg already carries its own
    // angular gradient in its stroke, and SvgImage tints through it, so the
    // fade survives without a second pass over the top.

    RotationAnimator on rotation {
        running: root.visible
        loops: Animation.Infinite
        duration: 2000
        from: 0 ; to: 360
    }

}
