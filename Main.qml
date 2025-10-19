import QtQuick
import QtQuick.Layouts
import QtQuick.Window
import QtQuick.Controls
import KriptonGui 1.0

Window {
    width: 500
    height: 350
    visible: true
    title: "Kripton"
    color: SystemPalette.window

    maximumWidth: width
    minimumWidth: width
    maximumHeight: main.height
    minimumHeight: main.height

    Component.onCompleted: {
        generatePasswordAndSetText();
    }

    property var colorMap: {
        "very low": "red",
        "low": "orange",
        "medium": "orange",
        "high": "lightgreen",
        "very high": "green"
    }

    Timer {
        id: slotMachineTimer
        interval: 80
        repeat: true
        property int runCount: 0
        property int totalSteps: 15

        onTriggered: {
            if (runCount >= totalSteps) {
                stop();
                runCount = 0;
                result_text.text = "<b>" + finalPassword + "</b>";
                updateEntropyInfo();
                return;
            }

            var charsToLock = Math.floor((finalPassword.length / totalSteps) * runCount);

            var lockedPart = finalPassword.substring(0, charsToLock);

            var spinningLength = finalPassword.length - charsToLock;
            var spinningPart = "";
            if (spinningLength > 0) {
                spinningPart = passwordUtils.GetPassword(spinningLength, lowercase_box.checked, uppercase_box.checked, numbers_box.checked, symbols_box.checked);
            }

            result_text.text = "<b>" + lockedPart + "</b>" + spinningPart;

            runCount++;
        }
    }

    property string finalPassword: ""

    function updateEntropyInfo() {
        var entropy = passwordUtils.GetEntropy(finalPassword);
        entropy_text.text = entropy.toFixed(2);
        entropy_level_text.text = passwordUtils.GetEntropyLevel(entropy);
    }

    function generatePasswordAndSetText() {
        if (length_input.value === "") {
            return;
        }

        var length = parseInt(length_input.value) || 4;
        length = Math.min(length, 250);
        length = Math.max(length, 4);

        finalPassword = passwordUtils.GetPassword(
            length,
            lowercase_box.checked,
            uppercase_box.checked,
            numbers_box.checked,
            symbols_box.checked
        );
        if (finalPassword !== "You must select a charset!") {
            slotMachineTimer.start();
        } else {
            result_text.text = finalPassword;
            return;
        }

        entropy_text.text = ""
        entropy_level_text.text = ""
        if (slotMachineTimer.running) {
            slotMachineTimer.stop();
        }
        slotMachineTimer.runCount = 0;
        slotMachineTimer.start();
    }

        Column {
            id: main
            anchors.fill: parent
            anchors.margins: 20
            spacing: 10

            Text {
                text: "Enter length for your password"
                font.family: "Arial"
                font.pixelSize: 18
                font.bold: true
                anchors.horizontalCenter: parent.horizontalCenter
                color: SystemPalette.windowText
            }

            SpinBox {
                anchors.horizontalCenter: parent.horizontalCenter
                id: length_input
                from: 4
                to: 250
                value: 30
                editable: true

                onValueChanged: {
                    generatePasswordAndSetText()
                }
            }

            Row {
                anchors.horizontalCenter: parent.horizontalCenter
                spacing: 10

                CharsetCheckBox { id: lowercase_box; text: "Lowercase"; checked: true }
                CharsetCheckBox { id: uppercase_box; text: "Uppercase"; checked: true }
                CharsetCheckBox { id: numbers_box; text: "Numbers"; checked: true }
                CharsetCheckBox { id: symbols_box; text: "Symbols"; checked: true }
            }

            RowLayout {
                spacing: 10
                anchors.horizontalCenter: parent.horizontalCenter
                Button {
                    id: generate_button
                    text: "Generate"

                    onClicked: {
                        generatePasswordAndSetText();
                    }
                }

                Button {
                    id:copy_button
                    text: qsTr("Copy")
                    display: AbstractButton.IconOnly
                    icon.source: "qrc:/icons/copy.png"
                    visible: (result_text.length > 0)
                    onClicked: {
                        copyUtils.CopyToClipboard(result_text.text)
                        copied_popup.open()
                    }
                }
            }

            RowLayout {
                visible: {
                    return !(result_text.text === "You must select a charset!") && !(length_input.value === "")
                }

                spacing: 10
                anchors.horizontalCenter: parent.horizontalCenter

                Rectangle {
                    width: 14
                    height: 14
                    radius: width/2
                    color: colorMap[entropy_level_text.text.toLowerCase()] || "transparent"

                    Behavior on color {
                        ColorAnimation { duration: 300 }
                    }
                }

                TextEdit {
                    id: entropy_text
                    wrapMode: Text.Wrap
                    font.pixelSize: 16
                    selectByMouse: true
                    readOnly: true
                    horizontalAlignment: Text.AlignHCenter
                    visible: (result_text.length > 0)
                }

                TextEdit {
                    id: entropy_level_text
                    wrapMode: Text.Wrap
                    font.pixelSize: 16
                    selectByMouse: true
                    readOnly: true
                    horizontalAlignment: Text.AlignHCenter
                    visible: (result_text.length > 0)
                }
            }

            TextEdit {
                id: result_text
                textFormat: TextEdit.RichText
                anchors.horizontalCenter: parent.horizontalCenter
                wrapMode: Text.Wrap
                width: 350
                font.pixelSize: 16
                selectByMouse: true
                readOnly: true
                horizontalAlignment: Text.AlignHCenter
                visible: (result_text.length > 0)
            }
        }

        Popup {
            id: copied_popup
            x: (parent.width - width) / 2
            y: parent.height-height - 2

            background: Rectangle {
                color: "darkgray"
                radius: 5
            }

            contentItem: Label {
                text: qsTr("Password copied to clipboard.")
                color: SystemPalette.text
                font.pixelSize: 16
            }
        }
}
