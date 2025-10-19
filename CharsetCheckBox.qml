import QtQuick
import QtQuick.Controls

CheckBox {

    contentItem: Text {
        id: label
        text: parent.text
        font: parent.font
        color: SystemPalette.windowText
        verticalAlignment: Text.AlignVcenter
        leftPadding: parent.indicator.width + parent.spacing
    }

    onCheckedChanged: {
        generatePasswordAndSetText();
    }
}
