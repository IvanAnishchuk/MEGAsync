import QtQuick 2.15
import QtQuick.Effects

import common 1.0

Item {
    id: root

    // Was `alias color: iconFill.color` when this tinted by masking a coloured
    // Rectangle with the image alpha (QtGraphicalEffects.OpacityMask, gone in
    // Qt6). MultiEffect colorizes the image directly, so there is no Rectangle
    // to alias to -- the property is now a plain one. Reads and writes from
    // callers are unchanged.
    property color color

    property alias source: image.source
    property alias sourceSize: image.sourceSize
    property alias imageWidth: image.width
    property alias imageHeight: image.height

    width: image.width
    height: image.height

    // Same trigger as before: an icon shows untinted until someone assigns a
    // colour, and from then on the colorized layer takes over.
    onColorChanged: {
        image.visible = false;
        colorizedImage.visible = true;
    }

    Image {
        id: image

        anchors.centerIn: parent
        visible: true
    }

    MultiEffect {
        id: colorizedImage

        anchors.fill: image
        source: image
        colorization: 1.0
        colorizationColor: root.color
        visible: false
    }
}
