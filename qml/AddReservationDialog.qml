import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Dialog {
    id: dialog
    modal: true
    title: "Agregar reserva"
    standardButtons: Dialog.Ok | Dialog.Cancel

    // Cargar mesas al abrir
    onOpened: {
        var list = databaseManager.availableTables(guests.value)
        tablesCombo.model = []

        for (var i = 0; i < list.length; i++) {
            var it = list[i]
            tablesCombo.model.push(it.id + " - " + it.description + " (" + it.seats + " personas)")
        }
    }

    // Fondo del diálogo
    background: Rectangle {
        color: "#1e1e1e"
        radius: 8
        border.color: "#333"
        border.width: 1
    }

    contentItem: ColumnLayout {
        spacing: 14
        width: 380

        // Nombre del cliente
        TextField {
            id: nameField
            Layout.fillWidth: true
            placeholderText: "Nombre del cliente"
            placeholderTextColor: "#bbbbbb"
            color: "white"
            font.pixelSize: 16
            background: Rectangle {
                color: "#000000"
                radius: 4
                border.color: "#555555"
            }
        }

        // Cantidad de personas
        SpinBox {
            id: guests
            Layout.fillWidth: true
            from: 1
            to: 20
            editable: true
            value: 1
            font.pixelSize: 16
            background: Rectangle {
                color: "#000000"
                radius: 4
                border.color: "#555555"
            }
            contentItem: Text {
                text: guests.displayText
                color: "white"
                anchors.centerIn: parent
                font.pixelSize: 16
            }
        }

        // Fecha / Hora
        TextField {
            id: datetime
            Layout.fillWidth: true
            placeholderText: "YYYY-MM-DD HH:MM"
            placeholderTextColor: "#bbbbbb"
            color: "white"
            font.pixelSize: 16
            background: Rectangle {
                color: "#000000"
                radius: 4
                border.color: "#555555"
            }
        }

        // Selección de mesas
        ComboBox {
            id: tablesCombo
            Layout.fillWidth: true
            model: ["Cargando..."]
            font.pixelSize: 16

            // Recuadro principal
            background: Rectangle {
                color: "#000000"
                radius: 4
                border.color: "#555555"
            }

            // Placeholder y texto seleccionado
            contentItem: Text {
                text: tablesCombo.currentIndex === -1 ? "Seleccione una mesa" : tablesCombo.currentText
                color: "white"
                anchors.verticalCenter: parent.verticalCenter
                anchors.left: parent.left
                anchors.leftMargin: 6
                font.pixelSize: 16
            }

            // Opciones desplegables
            palette {
                window: "#ffffff"           // fondo del desplegable
                text: "#000000"             // texto negro en opciones
                highlight: "#2962FF"        // azul al seleccionar
                highlightedText: "#ffffff"  // texto blanco al seleccionar
            }
        }
    }

    // Acción al aceptar
    onAccepted: {
        if (tablesCombo.currentIndex === -1) return

        var text = tablesCombo.currentText
        var tableId = parseInt(text.split("-")[0])

        if (databaseManager.addReservation(nameField.text,
                                           tableId,
                                           guests.value,
                                           datetime.text)) {
            reservationModel.refresh()
        }
    }
}






