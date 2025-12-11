import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    anchors.fill: parent
    color: "#1e1e1e" // Fondo oscuro moderno

    ColumnLayout {
        anchors.centerIn: parent
        spacing: 16
        width: parent.width * 0.55

        Text {
            text: "Iniciar Sesión"
            font.pixelSize: 32
            font.bold: true
            color: "white"
            horizontalAlignment: Text.AlignHCenter
            Layout.fillWidth: true
        }

        Text {
            text: "demo / demo"
            font.pixelSize: 16
            color: "#bbbbbb"
            horizontalAlignment: Text.AlignHCenter
            Layout.fillWidth: true
        }

        TextField {
            id: user
            placeholderText: "Usuario"
            Layout.fillWidth: true
            font.pixelSize: 16
        }

        TextField {
            id: pass
            placeholderText: "Contraseña"
            echoMode: TextInput.Password
            Layout.fillWidth: true
            font.pixelSize: 16
        }

        Button {
            text: "Entrar"
            Layout.fillWidth: true
            font.pixelSize: 18
            background: Rectangle {
                radius: 6
                color: "#2962FF" // Azul visible moderno
            }
            contentItem: Text {
                text: parent.text
                color: "white"
                anchors.centerIn: parent
                font.pixelSize: 18
                font.bold: true
            }
            onClicked: {
                if (databaseManager.checkLogin(user.text, pass.text)) {
                    stack.push("qrc:/qml/MainView.qml")
                } else {
                    errorDialog.open()
                }
            }
        }

        Dialog {
            id: errorDialog
            title: "Aviso"
            modal: true
            standardButtons: Dialog.Ok
            contentItem: Text {
                text: "Usuario o contraseña incorrectos."
                padding: 16
            }
        }
    }
}
