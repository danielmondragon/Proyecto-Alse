import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    anchors.fill: parent
    color: "#121212"   // Fondo elegante oscuro

    Column {
        anchors.fill: parent
        spacing: 12
        anchors.margins: 16

        // ---------------- Título + Botones -----------------
        Row {
            width: parent.width
            height: 40
            spacing: 12

            Text {
                text: "Reservaciones"
                font.pixelSize: 28
                font.bold: true
                color: "white"
            }

            // separador para empujar botones a la derecha
            Rectangle {
                width: 1
                height: 1
                color: "transparent"
                Layout.fillWidth: true
            }

            Button {
                text: "Nueva reserva"
                width: 140
                background: Rectangle { color: "#2962FF"; radius: 6 }
                contentItem: Text {
                    text: parent.text
                    anchors.centerIn: parent
                    color: "white"
                    font.bold: true
                }
                onClicked: addDialog.open()
            }

            Button {
                text: "Actualizar"
                width: 120
                background: Rectangle { color: "#424242"; radius: 6 }
                contentItem: Text {
                    text: parent.text
                    anchors.centerIn: parent
                    color: "white"
                    font.bold: true
                }
                onClicked: reservationModel.refresh()
            }
        }

        // ----------------- LISTA BONITA ---------------------
        ListView {
            id: listView
            width: parent.width
            height: parent.height - 70
            model: reservationModel
            spacing: 14
            clip: true

            delegate: Rectangle {
                width: listView.width
                height: 120
                radius: 12
                color: "#1f1f1f"
                border.color: "#333"
                border.width: 1

                Column {
                    anchors.fill: parent
                    anchors.margins: 12
                    spacing: 4

                    Text { text: "Cliente: " + resName;       color: "white";    font.pixelSize: 18 }
                    Text { text: "Mesa: " + resTableId + " (" + resTableDesc + ")"; color: "#bbbbbb" }
                    Text { text: "Personas: " + resGuests;    color: "#bbbbbb" }
                    Text { text: "Fecha/Hora: " + resDatetime; color: "#bbbbbb" }
                }
            }
        }
    }

    AddReservationDialog { id: addDialog }
}
